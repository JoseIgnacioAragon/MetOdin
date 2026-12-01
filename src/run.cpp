// The checker executes #run expressions and statements at compile time.
// #insert parses a string in the scope of the directive. #run values are written
// as typed Odin literals before the checker consumes them.
//
// Global dependency groups that can run directives and their prerequisites
// are checked before parallel checking. Procedure bodies with directives are
// deferred until the other bodies have finished checking.

gb_internal bool run_is_zero(u8 const *p, i64 size) {
	for (i64 i = 0; i < size; i++) {
		if (p[i] != 0) {
			return false;
		}
	}
	return true;
}

// A literal of `type` is a compound literal's braces, written after its type, else a value converted to it
gb_internal bool run_is_braced(Type *type) {
	switch (base_type(type)->kind) {
	case Type_Array:
	case Type_EnumeratedArray:
	case Type_Slice:
	case Type_Struct:
	case Type_BitSet:
		return true;
	}
	return false;
}

// What cannot be written, with the name of its type when it has one
gb_internal gbString run_type_error(Type *type, char const *what) {
	gbString s = gb_string_make(heap_allocator(), what);
	if (type->kind == Type_Named) {
		String name = type->Named.type_name->token.string;
		s = gb_string_appendc(s, " of type ");
		s = gb_string_append_length(s, name.text, name.len);
	}
	return s;
}

struct RunInteger {
	u64 lo;
	u64 hi;
};

// Of at most 16 bytes, sign extended when signed
gb_internal RunInteger run_read_integer(u8 const *p, i64 size, bool is_signed, bool big_endian) {
	RunInteger v = {};
	for (i64 i = 0; i < size; i++) {
		u8 b = big_endian ? p[i] : p[size-1-i];
		v.hi = (v.hi << 8) | (v.lo >> 56);
		v.lo = (v.lo << 8) | b;
	}
	i64 bits = size*8;
	if (is_signed && bits > 0 && bits < 128) {
		bool negative = bits <= 64 ? ((v.lo >> (bits-1)) & 1) != 0 : ((v.hi >> (bits-65)) & 1) != 0;
		if (negative) {
			if (bits < 64) {
				v.lo |= ~0ull << bits;
				v.hi = ~0ull;
			} else if (bits == 64) {
				v.hi = ~0ull;
			} else {
				v.hi |= ~0ull << (bits-64);
			}
		}
	}
	return v;
}

gb_internal RunInteger run_integer_of_i64(i64 value) {
	return RunInteger{cast(u64)value, value < 0 ? ~0ull : 0};
}

gb_internal gbString run_append_integer(gbString s, RunInteger v, bool is_signed) {
	if (is_signed && (v.hi >> 63) != 0) {
		s = gb_string_appendc(s, "-");
		v.lo = ~v.lo + 1;
		v.hi = ~v.hi + (v.lo == 0);
	}
	char digits[40];
	isize n = gb_count_of(digits);
	do {
		u64 remainder = v.hi % 10;
		v.hi /= 10;
		u64 x = (remainder << 32) | (v.lo >> 32);
		u64 q1 = x / 10;
		remainder = x % 10;
		x = (remainder << 32) | (v.lo & 0xffffffffull);
		u64 q0 = x / 10;
		remainder = x % 10;
		v.lo = (q1 << 32) | q0;
		digits[--n] = cast(char)('0' + remainder);
	} while (v.lo != 0 || v.hi != 0);
	return gb_string_append_length(s, digits + n, gb_count_of(digits) - n);
}

// As `0h` and the bits of the float, two hexadecimal digits per byte from the most significant, which reads back
// exactly
gb_internal gbString run_append_float(gbString s, u8 const *p, i64 size, bool big_endian) {
	char const *digits = "0123456789ABCDEF";
	s = gb_string_appendc(s, "0h");
	for (i64 i = 0; i < size; i++) {
		u8 b = big_endian ? p[i] : p[size-1-i];
		char pair[2] = {digits[b >> 4], digits[b & 0xF]};
		s = gb_string_append_length(s, pair, 2);
	}
	return s;
}

gb_internal gbString run_append_quoted(gbString s, String text) {
	char const *digits = "0123456789ABCDEF";
	s = gb_string_appendc(s, "\"");
	for (isize i = 0; i < text.len; i++) {
		u8 c = text.text[i];
		switch (c) {
		case '"':  s = gb_string_appendc(s, "\\\""); break;
		case '\\': s = gb_string_appendc(s, "\\\\"); break;
		case '\n': s = gb_string_appendc(s, "\\n");  break;
		case '\r': s = gb_string_appendc(s, "\\r");  break;
		case '\t': s = gb_string_appendc(s, "\\t");  break;
		default:
			if (c < 0x20 || c == 0x7F) {
				char escape[4] = {'\\', 'x', digits[c >> 4], digits[c & 0xF]};
				s = gb_string_append_length(s, escape, 4);
			} else {
				s = gb_string_append_length(s, &c, 1);
			}
			break;
		}
	}
	return gb_string_appendc(s, "\"");
}

// The name of the enum value `value` of `enum_type`, or none
gb_internal Entity *run_enum_field(Type *enum_type, i64 value) {
	Type *et = base_type(enum_type);
	for (Entity *field : et->Enum.fields) {
		if (exact_value_to_i64(field->Constant.value) == value) {
			return field;
		}
	}
	return nullptr;
}

// Within a compound literal, where the type is known, an enum value is written by its name
gb_internal gbString run_append_literal(gbString s, Type *type, u8 const *data, bool nested, gbString *error) {
	Type *t = base_type(type);
	i64 size = type_size_of(t);
	switch (t->kind) {
	case Type_Basic: {
		u32 flags = t->Basic.flags;
		bool big_endian = (flags & BasicFlag_EndianBig) != 0;
		if (t->Basic.kind == Basic_rune) {
			return run_append_integer(s, run_read_integer(data, 4, true, false), true);
		}
		if (flags & BasicFlag_Boolean) {
			return gb_string_appendc(s, run_is_zero(data, size) ? "false" : "true");
		}
		if (flags & BasicFlag_Integer) {
			bool is_signed = (flags & BasicFlag_Unsigned) == 0;
			return run_append_integer(s, run_read_integer(data, size, is_signed, big_endian), is_signed);
		}
		if (flags & BasicFlag_Float) {
			return run_append_float(s, data, size, big_endian);
		}
		switch (t->Basic.kind) {
		case Basic_string:
			return run_append_quoted(s, *cast(String const *)data);
		case Basic_cstring: {
			char const *text = *cast(char const *const *)data;
			if (text == nullptr) {
				return gb_string_appendc(s, "nil");
			}
			return run_append_quoted(s, make_string_c(text));
		}
		case Basic_string16:
		case Basic_cstring16:
			*error = run_type_error(type, "a UTF-16 string");
			return s;
		case Basic_rawptr:
			if (!run_is_zero(data, size)) {
				*error = run_type_error(type, "a value that is not nil");
				return s;
			}
			return gb_string_appendc(s, "nil");
		}
		break;
	}
	case Type_Enum: {
		Type *base = base_type(t->Enum.base_type);
		bool is_signed = (base->Basic.flags & BasicFlag_Unsigned) == 0;
		i64 value = cast(i64)run_read_integer(data, type_size_of(base), is_signed, false).lo;
		if (!nested) {
			return run_append_integer(s, run_integer_of_i64(value), true);
		}
		Entity *field = run_enum_field(t, value);
		if (field == nullptr) {
			*error = run_type_error(type, "an enum value without a name inside a compound literal");
			return s;
		}
		s = gb_string_appendc(s, ".");
		return gb_string_append_length(s, field->token.string.text, field->token.string.len);
	}
	case Type_BitSet: {
		RunInteger bits = run_read_integer(data, size, false, false);
		Type *elem = t->BitSet.elem;
		bool is_enum = elem != nullptr && base_type(elem)->kind == Type_Enum;
		s = gb_string_appendc(s, "{");
		isize count = 0;
		for (i64 i = 0; i <= t->BitSet.upper - t->BitSet.lower && i < 128; i++) {
			bool set = i < 64 ? ((bits.lo >> i) & 1) != 0 : ((bits.hi >> (i-64)) & 1) != 0;
			if (!set) {
				continue;
			}
			if (count++ > 0) {
				s = gb_string_appendc(s, ", ");
			}
			i64 element = t->BitSet.lower + i;
			if (!is_enum) {
				s = run_append_integer(s, run_integer_of_i64(element), true);
				continue;
			}
			Entity *field = run_enum_field(elem, element);
			if (field == nullptr) {
				*error = run_type_error(type, "an enum value without a name in a bit set");
				return s;
			}
			s = gb_string_appendc(s, ".");
			s = gb_string_append_length(s, field->token.string.text, field->token.string.len);
		}
		return gb_string_appendc(s, "}");
	}
	case Type_Array:
	case Type_Slice: {
		Type *elem = t->kind == Type_Array ? t->Array.elem : t->Slice.elem;
		u8 const *elements = data;
		i64 count = t->kind == Type_Array ? t->Array.count : 0;
		if (t->kind == Type_Slice) {
			elements = *cast(u8 const *const *)data;
			count = *cast(isize const *)(data + build_context.int_size);
		}
		i64 elem_size = type_size_of(elem);
		s = gb_string_appendc(s, "{");
		for (i64 i = 0; i < count; i++) {
			if (i > 0) {
				s = gb_string_appendc(s, ", ");
			}
			s = run_append_literal(s, elem, elements + i*elem_size, true, error);
			if (*error != nullptr) {
				return s;
			}
		}
		return gb_string_appendc(s, "}");
	}
	case Type_EnumeratedArray: {
		if (t->EnumeratedArray.is_sparse) {
			*error = run_type_error(type, "a sparse enumerated array");
			return s;
		}
		Type *elem = t->EnumeratedArray.elem;
		i64 elem_size = type_size_of(elem);
		i64 min_value = exact_value_to_i64(*t->EnumeratedArray.min_value);
		s = gb_string_appendc(s, "{");
		isize count = 0;
		// NOTE: every element, zeros included, as a literal naming some of them must name all
		for (i64 i = 0; i < t->EnumeratedArray.count; i++) {
			u8 const *element = data + i*elem_size;
			Entity *field = run_enum_field(t->EnumeratedArray.index, min_value + i);
			if (field == nullptr) {
				*error = run_type_error(type, "an element at an enum value without a name");
				return s;
			}
			if (count++ > 0) {
				s = gb_string_appendc(s, ", ");
			}
			s = gb_string_appendc(s, ".");
			s = gb_string_append_length(s, field->token.string.text, field->token.string.len);
			s = gb_string_appendc(s, " = ");
			s = run_append_literal(s, elem, element, true, error);
			if (*error != nullptr) {
				return s;
			}
		}
		return gb_string_appendc(s, "}");
	}
	case Type_Struct: {
		if (t->Struct.soa_kind != StructSoa_None) {
			*error = run_type_error(type, "a #soa structure");
			return s;
		}
		if (t->Struct.is_raw_union && !run_is_zero(data, size)) {
			*error = run_type_error(type, "a #raw_union that is not zero");
			return s;
		}
		type_set_offsets(t);
		s = gb_string_appendc(s, "{");
		isize count = 0;
		for_array(i, t->Struct.fields) {
			Entity *field = t->Struct.fields[i];
			u8 const *value = data + (t->Struct.is_raw_union ? 0 : t->Struct.offsets[i]);
			if (run_is_zero(value, type_size_of(field->type))) {
				continue;
			}
			String name = field->token.string;
			if (name.len == 0 || name == "_") {
				*error = run_type_error(type, "a field without a name that is not zero");
				return s;
			}
			if (count++ > 0) {
				s = gb_string_appendc(s, ", ");
			}
			s = gb_string_append_length(s, name.text, name.len);
			s = gb_string_appendc(s, " = ");
			s = run_append_literal(s, field->type, value, true, error);
			if (*error != nullptr) {
				return s;
			}
		}
		return gb_string_appendc(s, "}");
	}
	case Type_Pointer:
	case Type_MultiPointer:
	case Type_Proc:
	case Type_Union:
		if (!run_is_zero(data, size)) {
			*error = run_type_error(type, "a value that is not nil");
			return s;
		}
		return gb_string_appendc(s, "nil");
	}
	*error = run_type_error(type, "its type");
	return s;
}

// The value at `data` as an Odin literal of `type`; with `error` what of it cannot be written. Strings, booleans,
// integers, runes, floats, enums, bit sets, nil pointers, procedures and unions, and arrays, enumerated arrays, slices
// and structs of those can be written.
gb_internal String run_write_value(Type *type, u8 *data, gbString *error) {
	*error = nullptr;
	gbString s = gb_string_make(heap_allocator(), "");
	s = run_append_literal(s, type, data, false, error);
	String text = {};
	if (*error == nullptr) {
		text = copy_string(permanent_allocator(), make_string(cast(u8 *)s, gb_string_length(s)));
	}
	gb_string_free(s);
	return text;
}


gb_global BlockingMutex     run_deferred_mutex;
gb_global Array<ProcInfo *> run_deferred_bodies;    // see `run_defers_body`
gb_global i32 run_first_insert_source_id = I32_MAX;

gb_internal void run_begin_checking(void) {
	run_directives_present = run_source_has_directives.load(std::memory_order_relaxed);
	if (run_directives_present) {
		run_deferred_bodies = array_make<ProcInfo *>(heap_allocator());
		if (build_context.insert_source_dir.len != 0) {
			run_first_insert_source_id = cast(i32)gb_max(global_files.count, global_file_path_strings.count);
		}
	}
}

gb_internal bool run_has_directives(void) {
	return run_directives_present;
}

// Publish untyped expression types before a checked procedure becomes visible to the evaluator.
gb_internal void run_apply_untyped(Checker *c, UntypedExprInfoMap *untyped) {
	for (auto const &entry : *untyped) {
		Ast *expr = entry.key;
		ExprInfo *info = entry.value;
		if (expr != nullptr && info != nullptr) {
			add_type_and_value(&c->builtin_ctx, expr, info->mode, info->type, info->value);
		}
	}
	map_clear(untyped);
}

enum RunParseKind : u8 {
	RunParse_Expression,
	RunParse_Statements,
	RunParse_Declarations,
	RunParse_Fields,     // of a struct
	RunParse_EnumFields,
};

gb_internal bool run_insert_sources_enabled(void) {
	return build_context.insert_source_dir.len != 0;
}

gb_internal AstFile *run_insert_source_from_id(i32 file_id) {
	return file_id >= run_first_insert_source_id ? thread_safe_get_ast_file_from_id(file_id) : nullptr;
}

gb_internal AstFile *run_ast_file_owner(i32 file_id) {
	AstFile *file = thread_safe_get_ast_file_from_id(file_id);
	if (file != nullptr && file_id >= run_first_insert_source_id) {
		return file->run_parser->insert_owner;
	}
	return file;
}

gb_internal TokenPos run_insert_source_origin(i32 file_id) {
	AstFile *source = run_insert_source_from_id(file_id);
	return source != nullptr ? source->run_parser->origin : TokenPos{};
}

gb_internal TokenPos run_insert_directive_pos(TokenPos pos) {
	while (AstFile *source = run_insert_source_from_id(pos.file_id)) {
		pos = source->run_parser->origin;
	}
	return pos;
}

gb_internal bool run_insert_source_matches(char const *path, String text) {
	gbFile file = {};
	if (gb_file_open(&file, path) != gbFileError_None) {
		return false;
	}
	defer (gb_file_close(&file));
	if (gb_file_size(&file) != text.len) {
		return false;
	}
	char buffer[16*1024];
	for (isize offset = 0; offset < text.len; ) {
		isize count = gb_min(gb_size_of(buffer), text.len-offset);
		isize read = 0;
		if (!gb_file_read_at_check(&file, buffer, count, offset, &read) ||
		    read != count || memcmp(buffer, text.text+offset, count) != 0) {
			return false;
		}
		offset += count;
	}
	return true;
}

gb_internal bool run_write_insert_source(char const *path, String text) {
	gb_local_persist BlockingMutex write_mutex;
	MUTEX_GUARD(&write_mutex);
	if (run_insert_source_matches(path, text)) {
		return true;
	}
	gbString temporary = gb_string_make(heap_allocator(), path);
	defer (gb_string_free(temporary));
#if defined(GB_SYSTEM_WINDOWS)
	TEMPORARY_ALLOCATOR_GUARD();
	gb_local_persist std::atomic<u32> next_temporary;
	temporary = gb_string_append_fmt(temporary, ".%u.%u.tmp", cast(u32)GetCurrentProcessId(), next_temporary.fetch_add(1));
	wchar_t *temporary_wide = gb__alloc_utf8_to_ucs2(temporary_allocator(), temporary, nullptr);
	wchar_t *path_wide = gb__alloc_utf8_to_ucs2(temporary_allocator(), path, nullptr);
	if (temporary_wide == nullptr || path_wide == nullptr) {
		return false;
	}
	HANDLE file = CreateFileW(temporary_wide, GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (file == INVALID_HANDLE_VALUE) {
		return false;
	}
	DWORD written = 0;
	bool complete = text.len == 0 || (WriteFile(file, text.text, cast(DWORD)text.len, &written, nullptr) && written == text.len);
	complete = CloseHandle(file) && complete;
	if (complete && MoveFileExW(temporary_wide, path_wide, MOVEFILE_REPLACE_EXISTING)) {
		return true;
	}
	DeleteFileW(temporary_wide);
#else
	temporary = gb_string_appendc(temporary, ".XXXXXX");
	int file = mkstemp(temporary);
	if (file < 0) {
		return false;
	}
	isize offset = 0;
	while (offset < text.len) {
		isize written = write(file, text.text+offset, text.len-offset);
		if (written < 0 && errno == EINTR) {
			continue;
		}
		if (written <= 0) {
			break;
		}
		offset += written;
	}
	if (close(file) == 0 && offset == text.len && rename(temporary, path) == 0) {
		return true;
	}
	unlink(temporary);
#endif
	return false;
}

gb_internal AstFile *run_insert_source_file(CheckerContext *c, AstFile *file, String text, RunParserState *state) {
	TokenPos origin = state->origin;
	String from = get_file_path_string(origin.file_id);
	String package = file->pkg->name;
	String filename = remove_directory_from_path(from);
	String directory = build_context.insert_source_dir;
	gbString path = gb_string_make_length(heap_allocator(), directory.text, directory.len);
	defer (gb_string_free(path));
	if (!string_ends_with(directory, str_lit("/"))) {
		path = gb_string_appendc(path, "/");
	}
	if (package.len+filename.len <= 180) {
		path = gb_string_append_fmt(path, "%.*s_%.*s_", LIT(package), LIT(filename));
	}
	path = gb_string_append_fmt(path, "%d_%d_%llx", origin.line, origin.column,
	                           cast(unsigned long long)gb_fnv64a(from.text, from.len));
	u64 specialization = 0;
	for (DeclInfo *decl = c->curr_proc_decl; decl != nullptr; decl = decl->parent) {
		if (decl->proc != nullptr && decl->proc->gen_proc_type != nullptr) {
			specialization = (specialization ^ type_hash_canonical_type(decl->proc->gen_proc_type)) * 0x100000001b3ull;
		}
	}
	if (ErrorRecordInstantiation *instance = global_error_context.instantiations.records) {
		Type *record = base_type(instance->named_type);
		if (record->kind == Type_Struct && record->Struct.scope == c->scope) {
			specialization ^= type_hash_canonical_type(record->Struct.polymorphic_params);
		}
	}
	if (specialization != 0) {
		path = gb_string_append_fmt(path, "_%llx", cast(unsigned long long)specialization);
	}
	path = gb_string_appendc(path, ".odin");
	if (text.len > I32_MAX || !run_write_insert_source(path, text)) {
		error(origin, "Could not write generated #insert source '%s'", path);
		return nullptr;
	}

	AstFile *source = permanent_alloc_item<AstFile>();
	source->fullpath = copy_string(permanent_allocator(), make_string_c(path));
	source->filename = remove_directory_from_path(source->fullpath);
	source->directory = directory;
	state->insert_owner = file;
	source->run_parser = state;
	source->tokenizer.start = text.text ? text.text : cast(u8 *)"";
	source->tokenizer.end = source->tokenizer.start + text.len;

	MUTEX_GUARD(&global_files_mutex);
	source->id = cast(i32)gb_max(global_files.count, global_file_path_strings.count);
	array_resize(&global_files, source->id+1);
	array_resize(&global_file_path_strings, source->id+1);
	global_files[source->id] = source;
	global_file_path_strings[source->id] = source->fullpath;
	return source;
}

// `text` parsed as `kind` in the directive's scope, with parse errors reported at the source position.
gb_internal bool run_parse(CheckerContext *c, AstFile *file, String text, TokenPos pos, RunParseKind kind, Ast *site, Array<Ast *> *nodes) {
	i64 errors = global_error_collector.count.load();

	AstFile *f = permanent_alloc_item<AstFile>();
	// AST nodes belong to the directive's file; only token positions use the generated file.
	f->id                 = file->id;
	f->index_in_pkg       = file->index_in_pkg;
	f->flags              = file->flags;
	f->pkg                = file->pkg;
	f->scope              = file->scope;
	f->fullpath           = file->fullpath;
	f->filename           = file->filename;
	f->directory          = file->directory;
	f->vet_flags          = file->vet_flags;
	f->feature_flags      = file->feature_flags;
	f->analysis_flags     = file->analysis_flags;
	f->vet_flags_set      = file->vet_flags_set;
	f->feature_flags_set  = file->feature_flags_set;
	f->analysis_flags_set = file->analysis_flags_set;
	// NOTE: only marks that statements are within a procedure
	f->curr_proc = kind == RunParse_Statements ? site : nullptr;
	f->run_parser = permanent_alloc_item<RunParserState>();
	f->run_parser->origin = pos;
	f->run_parser->keep_final_newline = kind == RunParse_Statements || kind == RunParse_Declarations;
	f->tokenizer.curr_file_id = pos.file_id;
	f->tokenizer.diagnostic_position = &f->run_parser->origin;
	if (run_insert_sources_enabled() && run_directive_kind(site) == RunDirective_Insert) {
		Ast *expression = unparen_expr(site->CallExpr.args[0]);
		if (expression->kind != Ast_BasicLit || expression->BasicLit.token.kind != Token_String) {
			AstFile *source = run_insert_source_file(c, file, text, f->run_parser);
			if (source == nullptr) {
				return false;
			}
			f->fullpath = source->fullpath;
			f->tokenizer.curr_file_id = source->id;
			f->tokenizer.diagnostic_position = nullptr;
		}
	}
	array_init(&f->lookahead,   heap_allocator(), 0, 4);
	array_init(&f->token_edits, heap_allocator(), 0, 0);
	array_init(&f->comments,    heap_allocator(), 0, 0);
	array_init(&f->imports,     heap_allocator(), 0, 0);
	init_tokenizer_with_data(&f->tokenizer, f->fullpath, text.text ? cast(void const *)text.text : "", text.len);

	f->first_token = f->prev_token = f->curr_token = tokenize_next(f);
	if (f->curr_token.kind == Token_Comment) {
		consume_comment_groups(f, f->prev_token);
	}

	switch (kind) {
	case RunParse_Expression:
		array_add(nodes, parse_expr(f, false));
		break;
	case RunParse_Statements: {
		Array<Ast *> stmts = parse_stmt_list(f);
		array_add_elems(nodes, stmts.data, stmts.count);
		break;
	}
	case RunParse_Declarations:
		while (f->curr_token.kind != Token_EOF) {
			Ast *stmt = parse_stmt(f);
			if (stmt != nullptr && stmt->kind != Ast_EmptyStmt) {
				array_add(nodes, stmt);
			}
		}
		break;
	case RunParse_Fields: {
		isize name_count = 0;
		Ast *list = parse_field_list(f, &name_count, FieldFlag_Struct, Token_EOF, false, false);
		array_add_elems(nodes, list->FieldList.list.data, list->FieldList.list.count);
		break;
	}
	case RunParse_EnumFields: {
		Array<Ast *> fields = parse_enum_field_list(f);
		array_add_elems(nodes, fields.data, fields.count);
		break;
	}
	}
	if (f->curr_token.kind != Token_EOF) {
		syntax_error(f->curr_token, "Expected the end of the code made by #insert, got '%.*s'", LIT(token_strings[f->curr_token.kind]));
	}
	if (f->imports.count > 0) {
		syntax_error(f->imports[0], "Imports are not supported in code made by #insert");
	}
	if (f->invalid_token_pos.file_id != 0) {
		end_error_mute();
	}
	array_free(&f->lookahead);
	array_free(&f->token_edits);
	array_free(&f->comments);
	array_free(&f->imports);
	return global_error_collector.count.load() == errors;
}

gb_internal Slice<Ast *> run_parsed_slice(Array<Ast *> const &nodes) {
	Slice<Ast *> s = permanent_slice_make<Ast *>(nodes.count);
	for_array(i, nodes) {
		s[i] = nodes[i];
	}
	return s;
}

// `expr` checked as a directive's, apart from where it is: in a scope with a `context`, what it uses not depended on
// by the declaration it is in, and the types of its untyped expressions set
gb_internal void run_check_expression(CheckerContext *c, Operand *x, Ast *expr, Type *type_hint) {
	CheckerContext ctx = *c;
	ctx.scope = create_scope(c->info, c->scope);
	ctx.scope->flags |= ScopeFlag_ContextDefined;
	ctx.decl = make_decl_info(ctx.scope, c->decl);
	UntypedExprInfoMap untyped = {};
	map_init(&untyped);
	ctx.untyped = &untyped;
	// NOTE: a type, no value or a tuple is an error of the caller, as only a statement takes no value
	check_expr_base(&ctx, x, expr, type_hint);
	if (x->mode == Addressing_Builtin) {
		error(expr, "'%s' must be called", expr_to_string(expr));
		x->mode = Addressing_Invalid;
	}
	if (x->mode != Addressing_Invalid && x->mode != Addressing_Type && x->mode != Addressing_NoValue && x->type != nullptr &&
	    is_type_untyped(x->type) && !is_type_untyped_nil(x->type) && !is_type_untyped_uninit(x->type)) {
		convert_to_typed(&ctx, x, default_type(x->type), false);
	}
	run_apply_untyped(c->checker, &untyped);
	map_destroy(&untyped);
}

gb_internal bool run_insert_source_needs_literal(String text) {
	for (isize offset = 0; offset < text.len;) {
		if (text.text[offset] < 0x80) {
			offset += 1;
			continue;
		}
		Rune rune = 0;
		isize width = utf8_decode(text.text+offset, text.len-offset, &rune);
		if (rune == GB_RUNE_BOM || (rune == GB_RUNE_INVALID && width == 1)) return true;
		offset += width;
	}
	return false;
}

gb_internal void run_check_value(CheckerContext *c, Operand *o, Ast *call, String *insert_code = nullptr) {
	Ast *expr = call->CallExpr.args[0];
	Operand x = {};
	run_check_expression(c, &x, expr, nullptr);
	if (x.mode == Addressing_Invalid) {
		return;
	}
	if (x.mode == Addressing_Type) {
		error(call, "#run needs a value, '%s' is a type", expr_to_string(expr));
		return;
	}
	if (x.mode == Addressing_NoValue || x.type == nullptr) {
		error(call, "#run needs a value, '%s' has none", expr_to_string(expr));
		return;
	}
	if (is_type_tuple(x.type)) {
		error(call, "#run needs one value, '%s' has %td", expr_to_string(expr), x.type->Tuple.variables.count);
		return;
	}
	Type *type = x.type;
	AstFile *file = call->thread_safe_file();
	TokenPos pos = ast_token(call).pos;
	String literal = {};
	if (insert_code != nullptr && base_type(type) == t_string) {
		if (!run_interpret(expr, type, RunResult_Code, call, insert_code)) {
			return;
		}
		if (!run_insert_source_needs_literal(*insert_code)) {
			o->mode = Addressing_Constant;
			o->type = type;
			o->value = exact_value_string(*insert_code);
			add_type_and_value(c, call, o->mode, o->type, o->value);
			return;
		}
		gbString quoted = run_append_quoted(gb_string_make(heap_allocator(), ""), *insert_code);
		literal = copy_string(permanent_allocator(), make_string(cast(u8 *)quoted, gb_string_length(quoted)));
		gb_string_free(quoted);
	} else if (!run_interpret(expr, type, RunResult_Value, call, &literal)) {
		return;
	}
	auto nodes = array_make<Ast *>(heap_allocator());
	defer (array_free(&nodes));
	if (!run_parse(c, file, literal, pos, RunParse_Expression, call, &nodes)) {
		return;
	}
	call->CallExpr.run_code = run_parsed_slice(nodes);
	// NOTE: as `(T{...})` or `((T)(...))` would be
	if (run_is_braced(type)) {
		check_expr_with_type_hint(c, o, nodes[0], type);
	} else {
		check_expr(c, o, nodes[0]);
		if (o->mode != Addressing_Invalid) {
			check_cast(c, o, type);
		}
	}
	o->expr = call;
}

// The code the string `call`'s expression makes
gb_internal bool run_evaluate_code(CheckerContext *c, Ast *call, String *code) {
	ast_node(ce, CallExpr, call);
	Operand x = {};
	Ast *inner = unparen_expr(ce->args[0]);
	bool direct_run = run_directive_kind(inner) == RunDirective_Run && inner->CallExpr.args.count == 1;
	if (direct_run) {
		x.mode = Addressing_Invalid;
		x.expr = inner;
		run_check_value(c, &x, inner, code);
	} else {
		run_check_expression(c, &x, ce->args[0], t_string);
	}
	if (x.mode == Addressing_Invalid) {
		return false;
	}
	if (x.mode == Addressing_NoValue || x.mode == Addressing_Type || x.type == nullptr || !are_types_identical(base_type(x.type), t_string)) {
		error(call, "#insert expects a string, got %s", x.mode == Addressing_NoValue || x.type == nullptr ? "no value" : type_to_string(x.type));
		return false;
	}
	if (!direct_run && !run_interpret(ce->args[0], x.type, RunResult_Code, call, code)) {
		return false;
	}
	return true;
}

// `#run expr` for what it does
gb_internal void run_check_run_statement(CheckerContext *c, Ast *call) {
	ast_node(ce, CallExpr, call);
	Operand x = {};
	run_check_expression(c, &x, ce->args[0], nullptr);
	if (x.mode == Addressing_Invalid) {
		return;
	}
	if (x.mode == Addressing_Type) {
		error(call, "#run needs an expression, '%s' is a type", expr_to_string(ce->args[0]));
		return;
	}
	String none = {};
	run_interpret(ce->args[0], nullptr, RunResult_None, call, &none);
	add_type_and_value(c, call, Addressing_NoValue, nullptr, ExactValue{});
}

// `#run expr` as a value, of the type of `expr`, or `#insert expr` as an expression
gb_internal void run_check_directive(CheckerContext *c, Operand *o, Ast *call, Type *type_hint) {
	ast_node(ce, CallExpr, call);
	o->mode = Addressing_Invalid;
	o->type = t_invalid;
	o->expr = call;
	if (ce->args.count != 1) {
		error(call, "#%.*s expects one expression", LIT(ce->proc->BasicDirective.name.string));
		return;
	}
	if (run_directive_kind(call) == RunDirective_Insert) {
		AstFile *file = call->thread_safe_file();
		TokenPos pos = ast_token(call).pos;
		auto nodes = array_make<Ast *>(heap_allocator());
		defer (array_free(&nodes));
		String code = {};
		if (!run_evaluate_code(c, call, &code) || !run_parse(c, file, code, pos, RunParse_Expression, call, &nodes)) {
			return;
		}
		check_expr_with_type_hint(c, o, nodes[0], type_hint);
		call->viral_state_flags |= nodes[0]->viral_state_flags;
		ce->run_code = run_parsed_slice(nodes);
		ce->run_code_is_expr = true;
		o->expr = call;
		return;
	}

	run_check_value(c, o, call);
}

gb_internal bool run_check_call(CheckerContext *c, Operand *o, Ast *call, Type *type_hint, String name) {
	if (!run_is_directive(name)) {
		return false;
	}
	run_check_directive(c, o, call, type_hint);
	return true;
}

// A statement that is `#run expr` or `#insert expr`, checked; false for any other
gb_internal bool run_check_statement(CheckerContext *c, Ast *node, u32 flags) {
	ast_node(es, ExprStmt, node);
	RunDirectiveKind kind = run_directive_kind(es->expr);
	if (kind == RunDirective_None) {
		return false;
	}
	Ast *call = unparen_expr(es->expr);
	if (kind == RunDirective_Run) {
		run_check_run_statement(c, call);
		return true;
	}
	String code = {};
	auto nodes = array_make<Ast *>(heap_allocator());
	defer (array_free(&nodes));
	if (!run_evaluate_code(c, call, &code) || !run_parse(c, call->thread_safe_file(), code, ast_token(call).pos, RunParse_Statements, call, &nodes)) {
		return true;
	}
	call->CallExpr.run_code = run_parsed_slice(nodes);
	// NOTE: in this scope, as if written in place of the directive
	for (Ast *stmt : call->CallExpr.run_code) {
		check_stmt(c, stmt, flags);
	}
	return true;
}

// A file scope directive that is `#run expr` or `#insert expr`, checked; false for any other
gb_internal bool run_check_file_directive(CheckerContext *c, Ast *expr) {
	RunDirectiveKind kind = run_directive_kind(expr);
	if (kind == RunDirective_None) {
		return false;
	}
	Ast *call = unparen_expr(expr);
	if (kind == RunDirective_Run) {
		run_check_run_statement(c, call);
	} else if ((call->state_flags & StateFlag_BeenHandled) == 0) {
		error(call, "#insert at file scope is not supported within 'when' or 'foreign' blocks");
	}
	return true;
}

// A struct's fields, or an enum's, with the fields each `#insert` among them makes in its place
gb_internal Slice<Ast *> run_expand_fields(CheckerContext *c, Slice<Ast *> const &fields, bool is_enum) {
	if (fields.count == 0) {
		return fields;
	}
	AstFile *file = fields[0]->thread_safe_file();
	if (file == nullptr || file->run_parser == nullptr) {
		return fields;
	}
	auto insert_of = [is_enum](Ast *field) -> Ast * {
		if (is_enum) {
			if (field->kind == Ast_EnumFieldValue && field->EnumFieldValue.value == nullptr &&
			    run_directive_kind(field->EnumFieldValue.name) == RunDirective_Insert) {
				return unparen_expr(field->EnumFieldValue.name);
			}
		} else if (field->kind == Ast_Field && field->Field.names.count == 0 &&
		           run_directive_kind(field->Field.type) == RunDirective_Insert) {
			return unparen_expr(field->Field.type);
		}
		return nullptr;
	};
	bool any = false;
	for (Ast *field : fields) {
		any |= insert_of(field) != nullptr;
	}
	if (!any) {
		return fields;
	}
	auto expanded = array_make<Ast *>(heap_allocator(), 0, fields.count);
	defer (array_free(&expanded));
	auto nodes = array_make<Ast *>(heap_allocator());
	defer (array_free(&nodes));
	for (Ast *field : fields) {
		Ast *call = insert_of(field);
		if (call == nullptr) {
			array_add(&expanded, field);
			continue;
		}
		String code = {};
		array_clear(&nodes);
		if (!run_evaluate_code(c, call, &code) ||
		    !run_parse(c, call->thread_safe_file(), code, ast_token(call).pos, is_enum ? RunParse_EnumFields : RunParse_Fields, call, &nodes)) {
			continue;
		}
		Slice<Ast *> made = run_expand_fields(c, run_parsed_slice(nodes), is_enum);
		call->CallExpr.run_code = made;
		array_add_elems(&expanded, made.data, made.count);
	}
	return run_parsed_slice(expanded);
}

gb_internal bool run_insert_nodes(Checker *c, CheckerContext *ctx, AstFile *file, Slice<Ast *> const &code, UntypedExprInfoMap *untyped);

// The declarations a file scope `#insert` makes, collected in its file, with the directives among them queued as the
// file's are; true when it declared any
gb_internal bool run_insert_declaration(Checker *c, AstFile *file, Ast *decl) {
	if (decl->kind != Ast_ExprStmt || run_directive_kind(decl->ExprStmt.expr) != RunDirective_Insert) {
		return false;
	}
	Ast *call = unparen_expr(decl->ExprStmt.expr);
	call->state_flags |= StateFlag_BeenHandled;

	CheckerContext ctx = {};
	init_checker_context(&ctx, c);
	defer (destroy_checker_context(&ctx));
	UntypedExprInfoMap untyped = {};
	map_init(&untyped);
	defer (map_destroy(&untyped));
	reset_checker_context(&ctx, file, &untyped);

	String code = {};
	auto nodes = array_make<Ast *>(heap_allocator());
	defer (array_free(&nodes));
	if (!run_evaluate_code(&ctx, call, &code)) {
		return false;
	}
	if (!run_parse(&ctx, file, code, ast_token(call).pos, RunParse_Declarations, call, &nodes)) {
		return false;
	}
	call->CallExpr.run_code = run_parsed_slice(nodes);
	return run_insert_nodes(c, &ctx, file, call->CallExpr.run_code, &untyped);
}

// The declarations of the branch a `when` made by a file scope `#insert` chooses; true when it declared any
gb_internal bool run_insert_when(Checker *c, CheckerContext *ctx, AstFile *file, AstWhenStmt *ws, UntypedExprInfoMap *untyped) {
	Operand operand = {};
	check_expr(ctx, &operand, ws->cond);
	if (operand.mode != Addressing_Constant || !is_type_boolean(operand.type)) {
		error(ws->cond, "Non-constant condition in 'when' statement");
		return false;
	}
	if (operand.value.kind == ExactValue_Bool && operand.value.value_bool) {
		return run_insert_nodes(c, ctx, file, ws->body->BlockStmt.stmts, untyped);
	}
	if (ws->else_stmt == nullptr) {
		return false;
	}
	if (ws->else_stmt->kind == Ast_WhenStmt) {
		return run_insert_when(c, ctx, file, &ws->else_stmt->WhenStmt, untyped);
	}
	return run_insert_nodes(c, ctx, file, ws->else_stmt->BlockStmt.stmts, untyped);
}

// Collects the declarations of code made by a file scope `#insert`; a `when` among them chooses its branch once the
// others are declared, as a file's `when` does; true when it declared any
gb_internal bool run_insert_nodes(Checker *c, CheckerContext *ctx, AstFile *file, Slice<Ast *> const &code, UntypedExprInfoMap *untyped) {
	bool declared = false;
	auto values = array_make<Ast *>(heap_allocator());
	defer (array_free(&values));
	auto whens = array_make<Ast *>(heap_allocator());
	defer (array_free(&whens));
	for (Ast *node : code) {
		switch (node->kind) {
		case Ast_ValueDecl:
			array_add(&values, node);
			break;
		case Ast_WhenStmt:
			array_add(&whens, node);
			break;
		case Ast_ExprStmt:
			if (run_directive_kind(node->ExprStmt.expr) == RunDirective_Insert) {
				declared |= run_insert_declaration(c, file, node);
			} else if (node->ExprStmt.expr->kind == Ast_CallExpr && node->ExprStmt.expr->CallExpr.proc->kind == Ast_BasicDirective) {
				node->state_flags |= StateFlag_BeenHandled;
				array_add(&file->delayed_decls_queues[AstDelayQueue_Expr], node->ExprStmt.expr);
			} else {
				error(node, "Only declarations are allowed at file scope, got %.*s", LIT(ast_strings[node->kind]));
			}
			break;
		case Ast_BadDecl:
		case Ast_BadStmt:
			break;
		default:
			error(node, "%.*s is not supported in code made by #insert at file scope", LIT(ast_strings[node->kind]));
			break;
		}
	}
	if (values.count > 0) {
		// NOTE: the package's export queue is a ring sized for its files' declarations, which loses entries when it
		// grows once wrapped; it is empty here, so it is made anew to hold these
		MPMCQueue<AstPackageExportedEntity> *queue = &file->pkg->exported_entity_queue;
		GB_ASSERT(queue->count.load() == 0);
		isize names = 0;
		for (Ast *node : values) {
			names += node->ValueDecl.names.count;
		}
		mpmc_destroy(queue);
		queue->head_idx.store(0);
		queue->tail_idx.store(0);
		mpmc_init(queue, names);
		check_collect_entities(ctx, slice_from_array(values));
		// NOTE: in the package's scope at once, so a later `#insert` of the package names what this one declares
		check_export_entities_in_pkg(ctx, file->pkg, untyped);
		declared = true;
	}
	for (Ast *node : whens) {
		declared |= run_insert_when(c, ctx, file, &node->WhenStmt, untyped);
	}
	return declared;
}

// Before the global names are read without locking: the declarations each file scope `#insert` makes, in the order of
// the packages and their files; true when any declared one
gb_internal Array<AstPackage *> run_packages_in_order(Checker *c) {
	auto packages = array_make<AstPackage *>(heap_allocator(), 0, c->parser->packages.count);
	array_add_elems(&packages, c->parser->packages.data, c->parser->packages.count);
	natural_merge_sort(packages.data, packages.count, [](AstPackage *const &x, AstPackage *const &y) -> int {
		return isize_cmp(x->order, y->order);
	});
	return packages;
}

gb_internal void run_insert_declarations(Checker *c, bool *entities_in_order) {
	TIME_SECTION("insert file scope declarations");
	init_preload(c);
	auto packages = run_packages_in_order(c);
	defer (array_free(&packages));
	for (AstPackage *pkg : packages) {
		for (AstFile *file : pkg->files) {
			for (Ast *decl : file->decls) {
				if (run_insert_declaration(c, file, decl)) {
					*entities_in_order = false;
				}
			}
		}
	}
}

gb_internal void run_check_file_directives(Checker *c) {
	auto packages = run_packages_in_order(c);
	defer (array_free(&packages));
	for (AstPackage *pkg : packages) {
		for (AstFile *file : pkg->files) {
			if (file->delayed_decls_queues[AstDelayQueue_Expr].count != 0) {
				check_file_directives_worker_proc(file);
			}
		}
	}
}

gb_internal Slice<Ast *> run_expand_struct_fields(CheckerContext *c, Slice<Ast *> const &fields, isize *min_field_count) {
	Slice<Ast *> expanded = run_expand_fields(c, fields, false);
	if (expanded.data != fields.data) {
		*min_field_count = 0;
		for (Ast *field : expanded) {
			if (field->kind == Ast_Field) {
				*min_field_count += field->Field.names.count;
			} else if (field->kind == Ast_ValueDecl) {
				*min_field_count += field->ValueDecl.names.count;
			}
		}
	}
	return expanded;
}

gb_internal void run_check_global_groups(Checker *c, GlobalGroupGraph *g) {
	auto first = array_make<bool>(heap_allocator(), g->groups.count);
	auto work = array_make<i32>(heap_allocator());
	defer (array_free(&first));
	defer (array_free(&work));
	for_array(gi, g->groups) {
		first[gi] = false;
		GlobalGroup const &group = g->groups[gi];
		for (i32 k = 0; k < group.count; k++) {
			DeclInfo *d = g->nodes[g->members[group.start + k]]->decl_info;
			if (d != nullptr && d->decl_node != nullptr && d->decl_node->kind == Ast_ValueDecl && d->decl_node->ValueDecl.run_directives) {
				first[gi] = true;
				array_add(&work, cast(i32)gi);
				break;
			}
		}
	}

	// Workers may depend on directives. Check every prerequisite of a marked group before starting them.
	for (isize w = 0; w < work.count; w++) {
		i32 gi = work[w];
		GlobalGroup const &group = g->groups[gi];
		for (i32 k = 0; k < group.count; k++) {
			i32 v = g->members[group.start + k];
			for (i32 i = g->offsets[v]; i < g->offsets[v+1]; i++) {
				i32 prerequisite = g->group_of[g->targets[i]];
				if (!first[prerequisite]) {
					first[prerequisite] = true;
					array_add(&work, prerequisite);
				}
			}
		}
	}
	for_array(gi, g->groups) {
		if (!first[gi]) {
			continue;
		}
		check_global_group(c, g, cast(i32)gi);
		// Any group that can release this one has already done so.
		g->pending[gi].store(-1);
		for (i32 i = g->dependent_offsets[gi]; i < g->dependent_offsets[gi+1]; i++) {
			g->pending[g->dependents[i]].fetch_sub(1);
		}
	}
}

// While the bodies are checked in parallel, a body with a directive is kept for `run_check_deferred_bodies`, as one
// directive runs at a time and may need a body another thread is checking
gb_internal bool run_defers_body(ProcInfo *pi) {
	if (!global_procedure_body_in_worker_queue.load()) {
		return false;
	}
	Ast *literal = pi->decl->proc_lit;
	if (literal == nullptr || literal->kind != Ast_ProcLit || !literal->ProcLit.run_directives) {
		return false;
	}
	mutex_lock(&run_deferred_mutex);
	array_add(&run_deferred_bodies, pi);
	mutex_unlock(&run_deferred_mutex);
	return true;
}

gb_internal GB_COMPARE_PROC(run_proc_info_cmp) {
	ProcInfo *x = *cast(ProcInfo **)a;
	ProcInfo *y = *cast(ProcInfo **)b;
	TokenPos x_pos = run_insert_directive_pos(x->token.pos);
	TokenPos y_pos = run_insert_directive_pos(y->token.pos);
	if (x_pos.file_id != y_pos.file_id) {
		return x_pos.file_id < y_pos.file_id ? -1 : +1;
	}
	return i32_cmp(x_pos.offset, y_pos.offset);
}

// Once every other body is checked: the bodies with a directive, one at a time in source order
gb_internal void run_check_deferred_bodies(Checker *c) {
	UntypedExprInfoMap untyped = {};
	map_init(&untyped);
	defer (map_destroy(&untyped));
	for (;;) {
		mutex_lock(&run_deferred_mutex);
		Array<ProcInfo *> bodies = run_deferred_bodies;
		run_deferred_bodies = array_make<ProcInfo *>(heap_allocator());
		mutex_unlock(&run_deferred_mutex);
		if (bodies.count == 0) {
			array_free(&bodies);
			break;
		}
		gb_sort_array(bodies.data, bodies.count, run_proc_info_cmp);
		for (ProcInfo *pi : bodies) {
			map_clear(&untyped);
			check_proc_info(c, pi, &untyped);
		}
		array_free(&bodies);
		// Nested procedures checked by workers can add more deferred bodies.
		thread_pool_wait();
	}
}

gb_internal void run_print_timings(void) {
#if defined(GB_SYSTEM_WINDOWS) || (defined(GB_SYSTEM_LINUX) && defined(GB_ARCH_64_BIT))
	RunLane *lane = &run_owner_lane;
	if (!build_context.show_timings || lane->count == 0) return;
	f64 milliseconds_per_tick = 1000.0 / cast(f64)time_stamp__freq();
	gb_printf("#run: %td directives run in %.3f ms, %.3f ms of it checking the procedures they call\n",
	          lane->count, lane->ticks * milliseconds_per_tick, lane->check_ticks * milliseconds_per_tick);
	for (RunDirectiveTiming const &timing : lane->directive_timings) {
		gb_printf_err("DIRECTIVE %9.3f ms %s\n", timing.ticks * milliseconds_per_tick, token_pos_to_string(timing.position));
	}
	array_free(&lane->directive_timings);
#endif
}

// The text a `#caller_expression` parameter receives at a call: the whole call, or the argument given for the named parameter
gb_internal String caller_expression_text(ParameterValue const &param_value, TypeProc *procedure_type, Ast *call_expression) {
	Ast *orig = param_value.original_ast_expr;
	if (orig->kind == Ast_BasicDirective) {
		return make_string_c(expr_to_string_exact(call_expression, permanent_allocator()));
	}

	isize param_idx = -1;
	String param_str = {0};
	{
		Ast *call = unparen_expr(orig);
		GB_ASSERT(call->kind == Ast_CallExpr);
		ast_node(ce, CallExpr, call);
		GB_ASSERT(ce->proc->kind == Ast_BasicDirective);
		GB_ASSERT(ce->args.count == 1);
		Ast *target = ce->args[0];
		GB_ASSERT(target->kind == Ast_Ident);
		String target_str = target->Ident.token.string;

		param_idx = lookup_procedure_parameter(procedure_type, target_str);
		param_str = target_str;
	}
	GB_ASSERT(param_idx >= 0);


	Ast *target_expr = nullptr;
	ast_node(ce, CallExpr, call_expression);

	if (ce->split_args->positional.count > param_idx) {
		target_expr = ce->split_args->positional[param_idx];
	}

	for_array(i, ce->split_args->named) {
		Ast *arg = ce->split_args->named[i];
		ast_node(fv, FieldValue, arg);
		GB_ASSERT(fv->field->kind == Ast_Ident);
		String name = fv->field->Ident.token.string;
		if (name == param_str) {
			target_expr = fv->value;
			break;
		}
	}

	return make_string_c(expr_to_string_exact(target_expr, permanent_allocator()));
}

gb_internal void run_init_field_attribute_type(Checker *c) {
	t_type_info_field_attribute = find_core_type(c, str_lit("Type_Info_Field_Attribute"));
}

gb_internal void run_set_field_attributes(TypeStruct *info, isize capacity, isize i, Slice<FieldAttribute> attributes) {
	if (info->attributes == nullptr) {
		info->attributes = permanent_alloc_array<Slice<FieldAttribute>>(capacity);
	}
	info->attributes[i] = attributes;
}

gb_internal void run_set_enum_attributes(Type *enum_type, isize capacity, isize i, Slice<FieldAttribute> attributes) {
	if (enum_type->Enum.attributes == nullptr) {
		enum_type->Enum.attributes = permanent_alloc_array<Slice<FieldAttribute>>(capacity);
	}
	enum_type->Enum.attributes[i] = attributes;
}

gb_internal bool run_field_attributes_identical(Slice<FieldAttribute> const *a, Slice<FieldAttribute> const *b, isize count) {
	if (a == b) {
		return true;
	}
	for (isize i = 0; i < count; i++) {
		Slice<FieldAttribute> left = a ? a[i] : Slice<FieldAttribute>{};
		Slice<FieldAttribute> right = b ? b[i] : Slice<FieldAttribute>{};
		if (left.count != right.count) {
			return false;
		}
		for_array(j, left) {
			if (left[j].name != right[j].name || left[j].value != right[j].value) {
				return false;
			}
		}
	}
	return true;
}

gb_internal bool run_struct_attributes_identical(Type *x, Type *y) {
	return run_field_attributes_identical(x->Struct.attributes, y->Struct.attributes, x->Struct.fields.count);
}

gb_internal bool run_enum_attributes_identical(Type *x, Type *y) {
	return run_field_attributes_identical(x->Enum.attributes, y->Enum.attributes, x->Enum.fields.count);
}

gb_internal void run_write_canonical_field_attributes(TypeWriter *w, Slice<FieldAttribute> attributes) {
	for (FieldAttribute const &attribute : attributes) {
		type_writer_appendb(w, '@');
		type_writer_append(w, attribute.name.text, attribute.name.len);
		if (attribute.value.len != 0) {
			String s = quote_to_ascii(heap_allocator(), attribute.value);
			type_writer_appendb(w, '=');
			type_writer_append(w, s.text, s.len);
			gb_free(heap_allocator(), s.text);
		}
	}
}


gb_internal void run_sw_attribute(SemanticsWriter *w, String name, String value) {
	sw_map(w, 1 + (value.len > 0));
	sw_key(w, "name"); sw_string(w, name);
	if (value.len > 0) {
		sw_key(w, "value"); sw_string(w, value);
	}
	sw_map_end(w);
}

gb_internal bool run_sw_annotated_struct_field(SemanticsWriter *w, Type *type, isize field_index) {
	TypeStruct const &info = type->Struct;
	Slice<FieldAttribute> attributes = info.attributes[field_index];
	if (attributes.count == 0) {
		return false;
	}
	sw_map(w, 3);
	sw_key(w, "name");   sw_string(w, info.fields[field_index]->token.string);
	sw_key(w, "offset"); sw_int(w, info.offsets[field_index]);
	sw_key(w, "attributes");
	sw_array(w, attributes.count);
	for (FieldAttribute const &attribute : attributes) {
		run_sw_attribute(w, attribute.name, attribute.value);
	}
	sw_array_end(w);
	sw_map_end(w);
	return true;
}
