gb_global bool run_directives_present;
gb_global gb_thread_local Arena *run_compiler_scratch;
gb_global gb_thread_local Arena *run_compiler_permanent;

gb_internal gb_inline Arena *run_compiler_arena(ThreadArenaKind kind) {
	switch (kind) {
	case ThreadArena_Temporary: return run_compiler_scratch;
	case ThreadArena_Permanent: return run_compiler_permanent;
	}
	return nullptr;
}
