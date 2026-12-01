package run_native_parser

import "base:runtime"
import vmem "core:mem/virtual"
import "core:odin/ast"
import "core:odin/parser"

@(thread_local)
g_arena: vmem.Arena
@(thread_local)
g_arena_ready: bool

@(private)
get_arena_allocator :: proc() -> runtime.Allocator {
	if !g_arena_ready {
		err := vmem.arena_init_growing(&g_arena, 4 * 1024 * 1024)
		if err == .None {
			g_arena_ready = true
		}
	}
	if g_arena_ready {
		return vmem.arena_allocator(&g_arena)
	}
	return runtime.default_allocator()
}

@(export)
odin_run_native_parse_file :: proc "c" (
	p: ^parser.Parser,
	file: ^ast.File,
	use_default_warn: bool,
	use_default_err: bool,
) -> bool {
	context = runtime.default_context()
	alloc := get_arena_allocator()
	context.allocator = alloc
	context.temp_allocator = alloc

	saved_warn := p.warn
	saved_err := p.err
	p.warn = parser.default_warning_handler if use_default_warn else nil
	p.err = parser.default_error_handler if use_default_err else nil
	defer {
		p.warn = saved_warn
		p.err = saved_err
	}

	ok := parser.parse_file(p, file)

	// Clear dynamic-array allocators so VM code cannot accidentally invoke
	// a native Odin allocator_proc pointer through the #run VM.
	file.tags.allocator = {}
	file.decls.allocator = {}
	file.imports.allocator = {}
	file.comments.allocator = {}
	return ok
}
