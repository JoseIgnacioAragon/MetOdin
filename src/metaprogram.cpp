// `-metaprogram:<library>`: after type checking, the compiler loads the library and calls its
//
//     @(export) odin_metaprogram :: proc "c" (api: ^Metaprogram_Api)
//
// with what was checked: the semantics of the initial package, in the `-export-semantics` format as CBOR, which
// `core:odin/tool-format` reads. The metaprogram adds Odin files to the initial package with `add_file` and reports
// problems with `error`, which fail the command.
//
// When it adds any file, the compiler writes them to a temporary directory and runs the same command again, with them
// overlaid onto the package (`-overlay`, merged with one given) and without `-metaprogram`; that run's exit code is
// the command's. The first type check's errors are not reported then, as the added files may declare what it lacked.
// When it adds none, the command goes on as without the flag.

template <typename PrintFlag, typename PrintUsageLine>
gb_internal void print_metaprogram_help(PrintFlag print_flag, PrintUsageLine print_usage_line) {
	if (!print_flag("-metaprogram:<library>")) {
		return;
	}
	print_usage_line(2, "After type checking, calls odin_metaprogram in the library with what was checked, which can add files to the initial package.");
	print_usage_line(2, "When it adds any, the command runs again with them overlaid onto the package. Windows only.");
	print_usage_line(2, "Example: -metaprogram:meta.dll");
}

struct MetaprogramApi {
	u8 const *semantics;
	isize     semantics_len;
	u8 const *package_directory;
	isize     package_directory_len;
	void     *compiler;
	void    (*add_file)(void *compiler, u8 const *name, isize name_len, u8 const *text, isize text_len);
	void    (*error)   (void *compiler, u8 const *text, isize text_len);
};

struct MetaprogramFile {
	String name;
	String text;
};

struct MetaprogramState {
	Array<MetaprogramFile> files;
	isize                  error_count;
};

gb_internal void metaprogram_add_file(void *compiler, u8 const *name, isize name_len, u8 const *text, isize text_len) {
	MetaprogramState *state = cast(MetaprogramState *)compiler;
	MetaprogramFile file = {};
	file.name = copy_string(heap_allocator(), make_string(name, name_len));
	file.text = copy_string(heap_allocator(), make_string(text, text_len));
	array_add(&state->files, file);
}

gb_internal void metaprogram_error(void *compiler, u8 const *text, isize text_len) {
	MetaprogramState *state = cast(MetaprogramState *)compiler;
	gb_printf_err("%.*s\n", cast(int)text_len, text);
	state->error_count += 1;
}

gb_internal gbString metaprogram_append_json_string(gbString s, String const &text) {
	s = gb_string_appendc(s, "\"");
	for (isize i = 0; i < text.len; i++) {
		u8 c = text[i];
		if (c == '"' || c == '\\') {
			s = gb_string_append_length(s, "\\", 1);
		}
		s = gb_string_append_length(s, &c, 1);
	}
	return gb_string_appendc(s, "\"");
}

// One argument as CreateProcessW's command line parsing reads it back.
gb_internal gbString metaprogram_append_argument(gbString s, String const &arg) {
	s = gb_string_appendc(s, " \"");
	isize backslashes = 0;
	for (isize i = 0; i < arg.len; i++) {
		u8 c = arg[i];
		if (c == '\\') {
			backslashes += 1;
		} else {
			if (c == '"') {
				for (isize j = 0; j < backslashes + 1; j++) {
					s = gb_string_append_length(s, "\\", 1);
				}
			}
			backslashes = 0;
		}
		s = gb_string_append_length(s, &c, 1);
	}
	for (isize j = 0; j < backslashes; j++) {
		s = gb_string_append_length(s, "\\", 1);
	}
	return gb_string_appendc(s, "\"");
}

gb_internal bool metaprogram_file_name_valid(String const &name) {
	if (!string_ends_with(name, str_lit(".odin")) || name.len <= 5 || name[0] == '_') {
		return false;
	}
	for (isize i = 0; i < name.len; i++) {
		if (name[i] == '/' || name[i] == '\\' || name[i] == ':') {
			return false;
		}
	}
	return true;
}

gb_internal i32 system_exec_command_line_app(char const *name, char const *fmt, ...);

#if defined(GB_SYSTEM_WINDOWS)
gb_internal void metaprogram_remove_files(Array<String> const &paths, String const &directory) {
	if (build_context.keep_temp_files) {
		return;
	}
	for (String const &path : paths) {
		gb_file_remove(alloc_cstring(temporary_allocator(), path));
	}
	RemoveDirectoryW(cast(wchar_t const *)string_to_string16(temporary_allocator(), directory).text);
}
#endif

// True when the command is done, with its exit code; false when it goes on, the metaprogram having added nothing.
gb_internal bool run_metaprogram(Checker *c, Array<String> const &args, i32 *exit_code) {
	*exit_code = 1;
#if defined(GB_SYSTEM_WINDOWS)
	String16 library_path = string_to_string16(temporary_allocator(), build_context.metaprogram_file);
	HMODULE library = LoadLibraryW(cast(wchar_t const *)library_path.text);
	if (library == nullptr) {
		gb_printf_err("Unable to load the metaprogram '%.*s'\n", LIT(build_context.metaprogram_file));
		return true;
	}
	defer (FreeLibrary(library));
	auto metaprogram = cast(void (*)(MetaprogramApi *))GetProcAddress(library, "odin_metaprogram");
	if (metaprogram == nullptr) {
		gb_printf_err("The metaprogram '%.*s' exports no odin_metaprogram\n", LIT(build_context.metaprogram_file));
		return true;
	}

	Array<u8> semantics = semantics_bytes(c, SemanticsFormat_Cbor);
	defer (array_free(&semantics));
	String package_directory = c->info.init_package->fullpath;

	MetaprogramState state = {};
	state.files = array_make<MetaprogramFile>(heap_allocator());
	MetaprogramApi api = {};
	api.semantics             = semantics.data;
	api.semantics_len         = semantics.count;
	api.package_directory     = package_directory.text;
	api.package_directory_len = package_directory.len;
	api.compiler              = &state;
	api.add_file              = metaprogram_add_file;
	api.error                 = metaprogram_error;
	metaprogram(&api);

	if (state.error_count != 0) {
		return true;
	}
	if (state.files.count == 0) {
		*exit_code = 0;
		return false;
	}

	wchar_t temp_path[MAX_PATH+1] = {};
	DWORD temp_path_len = GetTempPathW(MAX_PATH+1, temp_path);
	if (temp_path_len == 0) {
		gb_printf_err("The metaprogram's files: no temporary directory\n");
		return true;
	}
	String temp = string16_to_string(heap_allocator(), make_string16(cast(u16 *)temp_path, temp_path_len));
	String directory = make_string_c(gb_bprintf("%.*sodin-metaprogram-%lu", LIT(temp), GetCurrentProcessId()));
	directory = copy_string(heap_allocator(), directory);
	String16 directory16 = string_to_string16(temporary_allocator(), directory);
	if (!CreateDirectoryW(cast(wchar_t const *)directory16.text, nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
		gb_printf_err("The metaprogram's files: unable to create '%.*s'\n", LIT(directory));
		return true;
	}

	auto written = array_make<String>(heap_allocator());
	defer (metaprogram_remove_files(written, directory));

	gbString overlay = gb_string_make(heap_allocator(), "{\"Replace\": {");
	defer (gb_string_free(overlay));
	isize entry_count = 0;
	for (OverlayEntry const &e : global_overlays) {
		overlay = gb_string_appendc(overlay, entry_count++ > 0 ? ", " : "");
		overlay = metaprogram_append_json_string(overlay, e.path);
		overlay = gb_string_appendc(overlay, ": ");
		overlay = metaprogram_append_json_string(overlay, e.replacement);
	}
	for (MetaprogramFile const &file : state.files) {
		if (!metaprogram_file_name_valid(file.name)) {
			gb_printf_err("The metaprogram added a file named '%.*s'; expected a name ending in .odin, without directories or a leading '_'\n", LIT(file.name));
			return true;
		}
		String path = concatenate3_strings(heap_allocator(), directory, str_lit("/"), file.name);
		gbFile f = {};
		if (gb_file_create(&f, alloc_cstring(temporary_allocator(), path)) != gbFileError_None) {
			gb_printf_err("The metaprogram's files: unable to create '%.*s'\n", LIT(path));
			return true;
		}
		gb_file_write(&f, file.text.text, file.text.len);
		gb_file_close(&f);
		array_add(&written, path);

		overlay = gb_string_appendc(overlay, entry_count++ > 0 ? ", " : "");
		overlay = metaprogram_append_json_string(overlay, concatenate3_strings(heap_allocator(), package_directory, str_lit("/"), file.name));
		overlay = gb_string_appendc(overlay, ": ");
		overlay = metaprogram_append_json_string(overlay, path);
	}
	overlay = gb_string_appendc(overlay, "}}");

	String overlay_path = concatenate_strings(heap_allocator(), directory, str_lit("/overlay.json"));
	{
		gbFile f = {};
		if (gb_file_create(&f, alloc_cstring(temporary_allocator(), overlay_path)) != gbFileError_None) {
			gb_printf_err("The metaprogram's files: unable to create '%.*s'\n", LIT(overlay_path));
			return true;
		}
		gb_file_write(&f, overlay, gb_string_length(overlay));
		gb_file_close(&f);
		array_add(&written, overlay_path);
	}

	wchar_t executable16[MAX_PATH+1] = {};
	DWORD executable_len = GetModuleFileNameW(nullptr, executable16, MAX_PATH+1);
	String executable = string16_to_string(heap_allocator(), make_string16(cast(u16 *)executable16, executable_len));

	gbString command = gb_string_make(heap_allocator(), "");
	defer (gb_string_free(command));
	command = metaprogram_append_argument(command, executable);
	bool overlay_added = false;
	for (isize i = 1; i < args.count; i++) {
		String arg = args[i];
		if (arg == "--" && !overlay_added) {
			command = metaprogram_append_argument(command, concatenate_strings(heap_allocator(), str_lit("-overlay:"), overlay_path));
			overlay_added = true;
		}
		if (!overlay_added && (string_starts_with(arg, str_lit("-metaprogram:")) || string_starts_with(arg, str_lit("-overlay:")))) {
			continue;
		}
		command = metaprogram_append_argument(command, arg);
	}
	if (!overlay_added) {
		command = metaprogram_append_argument(command, concatenate_strings(heap_allocator(), str_lit("-overlay:"), overlay_path));
	}

	// Past the space before the first argument
	*exit_code = system_exec_command_line_app("metaprogram", "%s", command + 1);
	return true;
#else
	gb_printf_err("-metaprogram is only supported on Windows\n");
	return true;
#endif
}


gb_internal bool set_metaprogram_path(ExactValue value) {
	GB_ASSERT(value.kind == ExactValue_String);
	String path = string_trim_whitespace(value.value_string);
	if (!is_build_flag_path_valid(path)) {
		gb_printf_err("Invalid -metaprogram path, got %.*s\n", LIT(path));
		return false;
	}
	build_context.metaprogram_file = path_to_full_path(heap_allocator(), path);
	return true;
}

gb_internal void prepare_metaprogram(void) {
	// The checker captures semantics for the plug-in even when no export file was requested.
	if (build_context.metaprogram_file.len != 0 && build_context.export_semantics_format == SemanticsFormat_Invalid) {
		build_context.export_semantics_format = SemanticsFormat_Cbor;
	}
}

gb_internal bool run_metaprogram_after_check(Checker *c, Array<String> const &args, i32 *exit_code) {
	if (build_context.metaprogram_file.len == 0) {
		return false;
	}
	MAIN_TIME_SECTION("metaprogram");
	return run_metaprogram(c, args, exit_code);
}
