// Runs checked procedures inside the compiler for `#run` and `#insert`, with nothing generated, linked or loaded.
//
// Values have the target's layout in this process's memory, so the target must be this machine: foreign procedures
// are called directly, by the Win64 convention. A procedure's body is checked when it is first called. A global is made
// when first used, from its initializer; the @(init) procedures of its package run after it.

enum RunFlow : u8 {
	RunFlow_Next,
	RunFlow_Break,
	RunFlow_Continue,
	RunFlow_Fallthrough,
	RunFlow_Return,
	RunFlow_Error,
};

struct RunLocal {
	Entity *entity;
	u8 *    data;
};

// What a scope runs as it ends, the last first: a `defer` statement, or the procedure a call deferred, with its arguments
struct RunDefer {
	Ast *  stmt; // nullptr for a deferred procedure
	u8 *   procedure;
	Type * type;
	u8 **  args;
	Ast *  call;
};
struct RunBytecodeProcedure;

struct RunFrame {
	Entity *        entity;        // of the procedure, nullptr for a directive or a procedure literal
	Array<RunLocal> locals;
	u8 *            context;       // nullptr until a "contextless" procedure sets one
	bool            context_owned; // `context` was copied in the current scope, so it may be written
	Array<RunDefer> defers;
	Entity *        branch_label;  // of the `break` or `continue` in flight, nullptr for the innermost statement
	RunFlow         pending;       // set by `or_return`, `or_break` and `or_continue` within an expression
	Type *          results;       // Type_Tuple, nullptr for none
	u8 *            result_data;   // laid out as `results`
	u8 *            return_data;   // named results captured before running defers
	RunBytecodeProcedure *     bytecode;
	u8 *            bytecode_memory;
	u16             state_flags;   // StateFlag_bounds_check or StateFlag_no_bounds_check of the statement being run
};

gb_internal u16 run_state_flags(u16 out, u16 in) {
	if (in & StateFlag_bounds_check) {
		out |= StateFlag_bounds_check;
		out &= ~StateFlag_no_bounds_check;
	} else if (in & StateFlag_no_bounds_check) {
		out |= StateFlag_no_bounds_check;
		out &= ~StateFlag_bounds_check;
	}
	return out;
}

gb_internal bool run_checks_bounds(RunFrame *f) {
	return !build_context.no_bounds_check && (f->state_flags & StateFlag_no_bounds_check) == 0;
}

struct RunConstantText {
	void *data;
	isize len;   // of the constant, in bytes
	isize count; // of u16 before the NUL, when wide
};

struct RunDefaultBytes {
	Entity *param;
	Entity *caller;
	u8 *data;
	RunDefaultBytes *next;
};

struct RunConstantBytes {
	Type *type;
	u8 *data;
	RunConstantBytes *next;
};

struct RunBytecodeCall;
struct RunBytecodeInstruction;
struct RunLaneGroup;
enum RunLaneBuiltin : u8 {
	RunLaneBuiltin_None,
	RunLaneBuiltin_Count,
	RunLaneBuiltin_Index,
	RunLaneBuiltin_Sync,
	RunLaneBuiltin_Broadcast,
	RunLaneBuiltin_Run,
	RunLaneBuiltin_TryRun,
	RunLaneBuiltin_PackageDeclarations,
	RunLaneBuiltin_Assertion,
};
struct RunBytecodeResume {
	RunBytecodeInstruction const *pc;
	RunBytecodeProcedure *procedure;
	u8 *memory;
	u8 *context;
	RunFrame *frame;
	u8 *destination;
	Ast *call;
	isize mark;
	RunBytecodeCall *deferred_site;
	Entity *deferred_entity;
};

struct RunDirectiveTiming {
	TokenPos position;
	u64 ticks;
};

struct RunLane {
	u8 *stack;           // reserved address space, committed as it is used, popped per call
	isize stack_used;
	isize stack_committed;
	isize depth;
	isize permanent;    // > 0 while initializing globals, whose memory must outlive the directive
	Ast *node;           // where a crash is reported
	RunLaneGroup *group;
	bool failed;
	isize lane_index;
	bool cancelled;
	bool preparation_miss;
	Arena scratch;
	Arena compiler_permanent;
	RunBytecodeResume bytecode_resume[512];
	RunFrame bytecode_frames[512];
	PtrMap<Entity *, u8 *> thread_locals;
	PtrMap<RunBytecodeCall *, RunBytecodeCall *> call_sites;
	PtrMap<void *, Selection> selections;
	u8 *                     context;         // the default context
	TokenPos                 error_pos;
	gbString                 error;
	u64                      ticks;           // spent running directives
	u64                      check_ticks;     // of `ticks`, spent checking what they call, the directives in it included
	isize                    nesting;         // of `run_interpret`, > 1 for a directive run while checking for another
	isize                    count;           // of directives run
	Array<RunDirectiveTiming> directive_timings;
};

gb_global RunLane run_owner_lane;
gb_global gb_thread_local RunLane *run_active_lane = &run_owner_lane;
#define run_current_lane (*run_active_lane)

struct RunShared {
	RecursiveMutex mutex;
	MemoryBlock *lane_permanent_blocks;
	AstPackage *api_package;
	PtrMap<Entity *, u8 *> thread_local_initializers;
	PtrMap<Entity *, u8 *>   globals;
	PtrMap<u64, u8 *>        type_infos;      // by typeid
	PtrMap<u64, Type *>      types;           // by typeid, of each typeid made
	PtrMap<u8 *, DeclInfo *> procedures;      // by the value of the procedure
	PtrMap<DeclInfo *, u8 *> procedure_values;
	PtrMap<Entity *, u8 *>   foreign;         // addresses of foreign procedures and variables
	PtrSet<AstPackage *>     initialized;     // packages whose @(init) procedures ran
	PtrMap<void *, Selection> selections;     // by the selector or field name node, or by the `using` field entity
	PtrMap<void *, RunConstantText> constant_texts;       // cstrings of constant strings, by their text
	PtrMap<void *, RunConstantText> constant_texts_utf16; // UTF-16 of constant strings, by their text
	PtrMap<Type *, u8 *>     map_infos;       // runtime.Map_Info, by the base map type
	PtrMap<Type *, u8 *>     map_cell_infos;  // runtime.Map_Cell_Info, by the type
	PtrMap<Ast *, RunDefaultBytes *> default_bytes;
	PtrMap<Ast *, RunConstantBytes *> constant_bytes;
};

gb_global RunShared run_shared;

gb_internal gbAllocator run_stack_allocator(void);

gb_internal RunFrame run_make_frame(void) {
	RunFrame f = {};
	f.locals = array_make<RunLocal>(heap_allocator());
	f.defers = array_make<RunDefer>(heap_allocator());
	return f;
}

// NOTE: what one iteration of a loop allocates is released as it ends, and the locals it declared with it, as compiled
// code reuses the same stack each iteration
struct RunIteration {
	isize mark;
	isize locals;
};

gb_internal RunIteration run_iteration_begin(RunFrame *f);
gb_internal void run_iteration_end(RunFrame *f, RunIteration const &iteration);

gb_global isize const RUN_STACK_RESERVE = 1ll<<34;
gb_global isize const RUN_STACK_COMMIT  = 64ll<<10;
gb_global isize const RUN_LANE_ARENA_BLOCK = 64ll<<10;
gb_global isize const RUN_MAX_DEPTH     = 512;

gb_internal void run_evaluate(RunFrame *f, Ast *expr, u8 *dst);
gb_internal void run_evaluate_to(RunFrame *f, Ast *expr, Type *type, u8 *dst);
gb_internal u8 *run_address(RunFrame *f, Ast *expr);
gb_internal u8 *run_lvalue_address(RunFrame *f, Ast *expr);
gb_internal bool run_check_body(DeclInfo *decl, Ast *at);
gb_internal void run_default_argument(RunFrame *f, Entity *param, TypeProc *pt, Ast *call, u8 *dst);
gb_internal RunFlow run_statement(RunFrame *f, Ast *stmt);
gb_internal void run_call(RunFrame *f, u8 *callee, Type *type, u8 **args, Array<Type *> const &c_vararg_types, Array<u8 *> const &c_varargs, u8 *dst, Ast *call);
gb_internal void run_call_ast(RunFrame *f, DeclInfo *decl, u8 **args, u8 *dst, Ast *call);
gb_internal u8 *run_type_info(Type *t);
gb_internal void run_compound(RunFrame *f, Type *t, Ast *expr, u8 *dst);
gb_internal void run_initialize_package(AstPackage *pkg);
gb_internal bool run_bytecode_call(RunFrame *f, DeclInfo *decl, u8 **args, u8 *dst, Ast *call);
gb_internal u8 *run_bytecode_local(RunFrame *f, Entity *e);
gb_internal void run_lane_builtin(RunLaneBuiltin kind, u8 *context, u8 *a, u8 *b, u8 *c, u8 *dst, Ast *at);

gb_internal RunLaneBuiltin run_lane_builtin_kind(Entity *e) {
	if (e == nullptr || e->pkg == nullptr) return RunLaneBuiltin_None;
	if (e->token.string == "default_assertion_contextless_failure_proc" && e->pkg == global_checker_ptr.load()->info.runtime_package) {
		return RunLaneBuiltin_Assertion;
	}
	if (e->pkg->name != "odin_run") return RunLaneBuiltin_None;
	if (run_shared.api_package == nullptr && run_current_lane.group == nullptr) {
		run_shared.api_package = try_get_core_package(&global_checker_ptr.load()->info, str_lit("odin/run"));
	}
	if (e->pkg != run_shared.api_package) return RunLaneBuiltin_None;
	String name = e->token.string;
	if (name == "lane_count") return RunLaneBuiltin_Count;
	if (name == "lane_index") return RunLaneBuiltin_Index;
	if (name == "lane_sync") return RunLaneBuiltin_Sync;
	if (name == "lane_broadcast") return RunLaneBuiltin_Broadcast;
	if (name == "run_lanes") return RunLaneBuiltin_Run;
	if (name == "try_run_lanes") return RunLaneBuiltin_TryRun;
	if (name == "package_declarations") return RunLaneBuiltin_PackageDeclarations;
	return RunLaneBuiltin_None;
}

gb_internal void run_fail(Ast *node, char const *fmt, ...) {
	RunLane *r = &run_current_lane;
	if (r->failed) {
		return;
	}
	r->failed = true;
	r->error_pos = node != nullptr ? ast_token(node).pos : TokenPos{};
	va_list va;
	va_start(va, fmt);
	r->error = gb_string_make(heap_allocator(), gb_bprintf_va(fmt, va));
	va_end(va);
}

gb_internal bool run_stopped(RunFrame *f) {
	return run_current_lane.failed || f->pending != RunFlow_Next;
}

gb_internal void run_lane_miss(Ast *at, char const *description, String name = {}) {
	if (run_current_lane.failed) return;
	run_current_lane.preparation_miss = true;
	run_fail(at, "#run lanes reached an unprepared %s '%.*s'", description, LIT(name));
}


gb_internal RUN_NOINLINE u8 *run_alloc_uninitialized(RunLane *r, isize size, isize align) {
	align = gb_max(align, cast(isize)1);
	if (r->permanent > 0) {
		return cast(u8 *)gb_alloc_align(heap_allocator(), gb_max(size, cast(isize)1), gb_max(align, cast(isize)16));
	}
	isize start = (r->stack_used + align-1) & ~(align-1);
	isize end   = start + gb_max(size, cast(isize)1);
	if (end > r->stack_committed) {
		isize committed = (end + RUN_STACK_COMMIT-1) & ~(RUN_STACK_COMMIT-1);
		if (committed > RUN_STACK_RESERVE ||
#if defined(GB_SYSTEM_WINDOWS)
		    VirtualAlloc(r->stack + r->stack_committed, committed - r->stack_committed, MEM_COMMIT, PAGE_READWRITE) == nullptr
#else
		    mprotect(r->stack + r->stack_committed, committed - r->stack_committed, PROT_READ | PROT_WRITE) != 0
#endif
		) {
			gb_printf_err("#run: out of memory\n");
			gb_exit(1);
		}
		r->stack_committed = committed;
	}
	r->stack_used = end;
	return r->stack + start;
}

gb_internal u8 *run_alloc(isize size, isize align) {
	u8 *p = run_alloc_uninitialized(&run_current_lane, size, align);
	if (size > 0) memset(p, 0, size);
	return p;
}

gb_internal void run_release(isize mark) {
	run_current_lane.stack_used = mark;
}

gb_internal RunIteration run_iteration_begin(RunFrame *f) {
	return RunIteration{run_current_lane.stack_used, f->locals.count};
}

gb_internal void run_iteration_end(RunFrame *f, RunIteration const &iteration) {
	f->locals.count = iteration.locals;
	run_release(iteration.mark);
}

// The size and alignment of a checked type, from those cached on its base type, as a named type's are not cached
// until every type is checked. A cached value is read without `type_size_of`, which stores a basic type's size on
// every call; a cached 0 is not, as the statically declared basic types start with 0 before they are sized.
gb_internal i64 run_size_of(Type *t) {
	t = base_type(t);
	if (t != nullptr) {
		i64 size = t->cached_size.load(std::memory_order_relaxed);
		if (size > 0) {
			return size;
		}
	}
	return type_size_of(t);
}

gb_internal i64 run_align_of(Type *t) {
	t = base_type(t);
	if (t != nullptr) {
		i64 align = t->cached_align.load(std::memory_order_relaxed);
		if (align > 0) {
			return align;
		}
	}
	return type_align_of(t);
}

gb_internal u8 *run_alloc(Type *t) {
	// NOTE: `nil` and `---` have no storage; what they convert to is zeroed, see `run_convert`
	if (t == nullptr || is_type_untyped_nil(t)) {
		return run_alloc(0, 1);
	}
	return run_alloc(run_size_of(t), run_align_of(t));
}

gb_internal u8 *run_alloc_permanent(isize size) {
	run_current_lane.permanent += 1;
	u8 *p = run_alloc(size, 16);
	run_current_lane.permanent -= 1;
	return p;
}

// `run_alloc` as an allocator, whose memory is released with the rest of the call's as it returns, and never before
gb_internal GB_ALLOCATOR_PROC(run_stack_allocator_proc) {
	switch (type) {
	case gbAllocation_Alloc:
		return run_alloc(size, alignment);
	case gbAllocation_Resize: {
		u8 *p = run_alloc(size, alignment);
		if (old_memory != nullptr) {
			gb_memmove(p, old_memory, gb_min(size, old_size));
		}
		return p;
	}
	case gbAllocation_Free:
	case gbAllocation_FreeAll:
		break;
	}
	return nullptr;
}

gb_internal gbAllocator run_stack_allocator(void) {
	gbAllocator a = {run_stack_allocator_proc, nullptr};
	return a;
}


gb_internal u64 run_byte_swap(u64 v, i64 size) {
	switch (size) {
	case 2: return _byteswap_ushort(cast(u16)v);
	case 4: return _byteswap_ulong(cast(u32)v);
	case 8: return _byteswap_uint64(v);
	}
	return v;
}

gb_internal bool run_is_signed(Type *t) {
	t = core_type(t);
	return (is_type_integer(t) && !is_type_unsigned(t)) || is_type_rune(t);
}

// Any value of at most 8 bytes, sign extended when signed
gb_internal u64 run_load(Type *t, u8 *p) {
	i64 size = run_size_of(t);
	GB_ASSERT(size <= 8);
	u64 v = 0;
	gb_memmove(&v, p, size);
	if (is_type_different_to_arch_endianness(t)) {
		v = run_byte_swap(v, size);
	}
	if (size < 8 && size > 0 && run_is_signed(t) && (v & (1ull << (size*8-1))) != 0) {
		v |= ~0ull << (size*8);
	}
	return v;
}

gb_internal void run_store(Type *t, u8 *p, u64 v) {
	i64 size = run_size_of(t);
	GB_ASSERT(size <= 8);
	if (is_type_boolean(t)) {
		v = v != 0;
	}
	if (is_type_different_to_arch_endianness(t)) {
		v = run_byte_swap(v, size);
	}
	gb_memmove(p, &v, size);
}

gb_internal f64 run_load_float(Type *t, u8 *p) {
	u64 bits = 0;
	i64 size = run_size_of(t);
	gb_memmove(&bits, p, size);
	if (is_type_different_to_arch_endianness(t)) {
		bits = run_byte_swap(bits, size);
	}
	if (size == 4) {
		f32 x = 0;
		gb_memmove(&x, &bits, 4);
		return x;
	}
	f64 x = 0;
	gb_memmove(&x, &bits, 8);
	return x;
}

gb_internal void run_store_float(Type *t, u8 *p, f64 v) {
	u64 bits = 0;
	i64 size = run_size_of(t);
	if (size == 4) {
		f32 x = cast(f32)v;
		gb_memmove(&bits, &x, 4);
	} else {
		gb_memmove(&bits, &v, 8);
	}
	if (is_type_different_to_arch_endianness(t)) {
		bits = run_byte_swap(bits, size);
	}
	gb_memmove(p, &bits, size);
}

// Values stored as integers: integers, runes, enums, booleans, bit sets, pointers, procedures and typeids
gb_internal bool run_is_integral(Type *t) {
	t = core_type(t);
	switch (t->kind) {
	case Type_Basic:
		return (t->Basic.flags & (BasicFlag_Integer|BasicFlag_Rune|BasicFlag_Boolean|BasicFlag_Pointer)) != 0 ||
		       t->Basic.kind == Basic_typeid || t->Basic.kind == Basic_uintptr;
	case Type_Pointer:
	case Type_MultiPointer:
	case Type_Proc:
	case Type_BitSet:
		return true;
	}
	return false;
}

// A 128-bit integer as its low and high words; one of at most 8 bytes is widened, sign extended when signed
gb_internal bool run_is_integer_128(Type *t) {
	t = core_type(t);
	return t->kind == Type_Basic && (t->Basic.flags & BasicFlag_Integer) != 0 && run_size_of(t) == 16;
}

gb_internal void run_load_128(Type *t, u8 *p, u64 *low, u64 *high) {
	if (run_size_of(t) == 16) {
		gb_memmove(low, p, 8);
		gb_memmove(high, p + 8, 8);
		return;
	}
	*low = run_load(t, p);
	*high = run_is_signed(t) && (*low >> 63) != 0 ? ~0ull : 0;
}

gb_internal void run_store_128(Type *t, u8 *p, u64 low, u64 high) {
	if (run_size_of(t) == 16) {
		gb_memmove(p, &low, 8);
		gb_memmove(p + 8, &high, 8);
		return;
	}
	run_store(t, p, low);
}

// Unsigned 128-bit division, quotient and remainder, by bits
gb_internal void run_divide_128(u64 xl, u64 xh, u64 yl, u64 yh, u64 *ql, u64 *qh, u64 *rl, u64 *rh) {
	u64 q_low = 0, q_high = 0, r_low = 0, r_high = 0;
	for (i32 i = 127; i >= 0; i--) {
		r_high = (r_high << 1) | (r_low >> 63);
		r_low  = (r_low << 1) | (((i >= 64 ? xh >> (i - 64) : xl >> i)) & 1);
		if (r_high > yh || (r_high == yh && r_low >= yl)) {
			u64 borrow = r_low < yl;
			r_low  -= yl;
			r_high -= yh + borrow;
			if (i >= 64) {
				q_high |= 1ull << (i - 64);
			} else {
				q_low |= 1ull << i;
			}
		}
	}
	*ql = q_low; *qh = q_high; *rl = r_low; *rh = r_high;
}

gb_internal bool run_arithmetic_128(TokenKind op, Type *t, u8 *a, Type *rt, u8 *b, u8 *dst, Ast *at) {
	u64 xl = 0, xh = 0, yl = 0, yh = 0;
	run_load_128(t, a, &xl, &xh);
	run_load_128(rt, b, &yl, &yh);
	bool is_signed = run_is_signed(t);
	u64 rl = 0, rh = 0;
	switch (op) {
	case Token_Add:    rl = xl + yl; rh = xh + yh + (rl < xl); break;
	case Token_Sub:    rl = xl - yl; rh = xh - yh - (xl < yl); break;
	case Token_Mul: {
		u64 high = 0;
		rl = _umul128(xl, yl, &high);
		rh = high + xl*yh + xh*yl;
		break;
	}
	case Token_And:    rl = xl & yl;  rh = xh & yh;  break;
	case Token_Or:     rl = xl | yl;  rh = xh | yh;  break;
	case Token_Xor:    rl = xl ^ yl;  rh = xh ^ yh;  break;
	case Token_AndNot: rl = xl & ~yl; rh = xh & ~yh; break;
	case Token_Shl:
	case Token_Shr: {
		u64 n = yh != 0 ? 128 : yl;
		u64 fill = op == Token_Shr && is_signed && (xh >> 63) != 0 ? ~0ull : 0;
		if (n >= 128) {
			rl = op == Token_Shl ? 0 : fill;
			rh = op == Token_Shl ? 0 : fill;
		} else if (n == 0) {
			rl = xl; rh = xh;
		} else if (op == Token_Shl) {
			rh = n >= 64 ? xl << (n - 64) : (xh << n) | (xl >> (64 - n));
			rl = n >= 64 ? 0 : xl << n;
		} else {
			rl = n >= 64 ? (n == 64 ? xh : (xh >> (n - 64)) | (fill << (128 - n))) : (xl >> n) | (xh << (64 - n));
			rh = n >= 64 ? fill : (xh >> n) | (n > 0 ? fill << (64 - n) : 0);
		}
		break;
	}
	case Token_Quo: case Token_Mod: case Token_ModMod: {
		if (yl == 0 && yh == 0) {
			run_fail(at, "#run divided by zero");
			return true;
		}
		bool x_negative = is_signed && (xh >> 63) != 0;
		bool y_negative = is_signed && (yh >> 63) != 0;
		auto negate = [](u64 *l, u64 *h) { *l = ~*l + 1; *h = ~*h + (*l == 0); };
		if (x_negative) negate(&xl, &xh);
		if (y_negative) negate(&yl, &yh);
		u64 ql = 0, qh = 0, ml = 0, mh = 0;
		run_divide_128(xl, xh, yl, yh, &ql, &qh, &ml, &mh);
		if (x_negative != y_negative) negate(&ql, &qh);
		if (x_negative) negate(&ml, &mh);
		if (op == Token_ModMod && (ml != 0 || mh != 0) && x_negative != y_negative) {
			u64 al = 0, ah = 0;
			run_load_128(rt, b, &al, &ah);
			u64 sl = ml + al;
			mh = mh + ah + (sl < ml);
			ml = sl;
		}
		if (op == Token_Quo) {
			rl = ql; rh = qh;
		} else {
			rl = ml; rh = mh;
		}
		break;
	}
	default:
		return false;
	}
	run_store_128(t, dst, rl, rh);
	return true;
}

gb_internal bool run_compare_128(TokenKind op, Type *t, u8 *a, u8 *b) {
	u64 xl = 0, xh = 0, yl = 0, yh = 0;
	run_load_128(t, a, &xl, &xh);
	run_load_128(t, b, &yl, &yh);
	i32 order = 0;
	if (xh != yh) {
		order = run_is_signed(t) ? (cast(i64)xh < cast(i64)yh ? -1 : 1) : (xh < yh ? -1 : 1);
	} else if (xl != yl) {
		order = xl < yl ? -1 : 1;
	}
	switch (op) {
	case Token_CmpEq: return order == 0;
	case Token_NotEq: return order != 0;
	case Token_Lt:    return order < 0;
	case Token_LtEq:  return order <= 0;
	case Token_Gt:    return order > 0;
	case Token_GtEq:  return order >= 0;
	}
	return false;
}

gb_internal bool run_check_scalar(Type *t, Ast *at) {
	if (run_size_of(t) > 8) {
		run_fail(at, "#run cannot run operations on %s yet", type_to_string(t));
		return false;
	}
	if (is_type_float(t) && run_size_of(t) == 2) {
		run_fail(at, "#run cannot run operations on f16 yet");
		return false;
	}
	return true;
}

gb_internal String run_string(u8 *p) {
	return make_string(*cast(u8 **)p, *cast(isize *)(p + build_context.int_size));
}

gb_internal void run_write_string(u8 *p, String s) {
	*cast(u8 **)p = s.text;
	*cast(isize *)(p + build_context.int_size) = s.len;
}


gb_internal u64 run_typeid(Type *t) {
	t = default_type(t);
	u64 id = type_hash_canonical_type(t);
	if (map_get(&run_shared.types, id) == nullptr) {
		if (run_current_lane.group != nullptr) {
			run_lane_miss(run_current_lane.node, "type");
			return id;
		}
		map_set(&run_shared.types, id, t);
	}
	return id;
}

gb_internal Type *run_type_of_typeid(u64 id) {
	Type **t = map_get(&run_shared.types, id);
	return t != nullptr ? *t : nullptr;
}

gb_internal u8 *run_field_at(u8 *base, Type *t, isize index, Type **field_type) {
	return base + type_offset_of(t, index, field_type);
}

gb_internal void run_set_integer(u8 *base, Type *t, isize index, u64 v) {
	Type *ft = nullptr;
	u8 *p = run_field_at(base, t, index, &ft);
	run_store(ft, p, v);
}

gb_internal void run_set_pointer(u8 *base, Type *t, isize index, void *v) {
	*cast(void **)run_field_at(base, t, index, nullptr) = v;
}

gb_internal void run_set_string(u8 *base, Type *t, isize index, String s) {
	run_write_string(run_field_at(base, t, index, nullptr), s);
}

gb_internal void run_set_slice(u8 *base, Type *t, isize index, void *data, isize count) {
	u8 *p = run_field_at(base, t, index, nullptr);
	*cast(void **)p = data;
	*cast(isize *)(p + build_context.int_size) = count;
}

gb_internal void run_write_location(u8 *dst, String procedure, TokenPos pos) {
	String file = get_file_path_string(pos.file_id);
	i32 line = pos.line;
	i32 column = pos.column;
	switch (build_context.source_code_location_info) {
	case SourceCodeLocationInfo_Normal:
		break;
	case SourceCodeLocationInfo_Obfuscated:
		file = obfuscate_string(file, "F");
		procedure = obfuscate_string(procedure, "P");
		line = obfuscate_i32(line);
		column = obfuscate_i32(column);
		break;
	case SourceCodeLocationInfo_Filename:
		file = last_path_element(file);
		break;
	case SourceCodeLocationInfo_None:
		file = {};
		procedure = {};
		line = 0;
		column = 0;
		break;
	}
	Type *t = t_source_code_location;
	run_set_string (dst, t, 0, file);
	run_set_integer(dst, t, 1, cast(u64)cast(i64)line);
	run_set_integer(dst, t, 2, cast(u64)cast(i64)column);
	run_set_string (dst, t, 3, procedure);
}

gb_internal Type *run_type_info_record_type(Type *t) {
	switch (t->kind) {
	case Type_Named: return t_type_info_named;
	case Type_Basic: {
		u32 flags = t->Basic.flags;
		switch (t->Basic.kind) {
		case Basic_bool: case Basic_b8: case Basic_b16: case Basic_b32: case Basic_b64:
			return t_type_info_boolean;
		case Basic_rune:
			return t_type_info_rune;
		case Basic_rawptr:
			return t_type_info_pointer;
		case Basic_string: case Basic_cstring: case Basic_string16: case Basic_cstring16:
			return t_type_info_string;
		case Basic_any:
			return t_type_info_any;
		case Basic_typeid:
			return t_type_info_typeid;
		default:
			if (flags & BasicFlag_Integer)    return t_type_info_integer;
			if (flags & BasicFlag_Float)      return t_type_info_float;
			if (flags & BasicFlag_Complex)    return t_type_info_complex;
			if (flags & BasicFlag_Quaternion) return t_type_info_quaternion;
			return nullptr;
		}
	}
	case Type_Pointer:                   return t_type_info_pointer;
	case Type_MultiPointer:              return t_type_info_multi_pointer;
	case Type_SoaPointer:                return t_type_info_soa_pointer;
	case Type_Array:                     return t_type_info_array;
	case Type_EnumeratedArray:           return t_type_info_enumerated_array;
	case Type_DynamicArray:              return t_type_info_dynamic_array;
	case Type_FixedCapacityDynamicArray: return t_type_info_fixed_capacity_dynamic_array;
	case Type_Slice:                     return t_type_info_slice;
	case Type_Proc:                      return t_type_info_procedure;
	case Type_Tuple:                     return t_type_info_parameters;
	case Type_Enum:                      return t_type_info_enum;
	case Type_Union:                     return t_type_info_union;
	case Type_Struct:                    return t_type_info_struct;
	case Type_Map:                       return t_type_info_map;
	case Type_BitSet:                    return t_type_info_bit_set;
	case Type_SimdVector:                return t_type_info_simd_vector;
	case Type_Matrix:                    return t_type_info_matrix;
	case Type_BitField:                  return t_type_info_bit_field;
	}
	return nullptr;
}

// As the backend's type information, except the `equal` procedures and `Map_Info`, which are nil
gb_internal u8 *run_type_info(Type *t) {
	t = default_type(t);
	u64 id = run_typeid(t);
	if (u8 **found = map_get(&run_shared.type_infos, id)) {
		return *found;
	}
	if (run_current_lane.group != nullptr) {
		run_lane_miss(run_current_lane.node, "type info");
		return nullptr;
	}
	Type *tag = run_type_info_record_type(t);
	u8 *ti = run_alloc_permanent(run_size_of(tag != nullptr ? tag : t_type_info));
	map_set(&run_shared.type_infos, id, ti);

	run_set_integer(ti, t_type_info, 0, cast(u64)run_size_of(t));
	run_set_integer(ti, t_type_info, 1, cast(u64)run_align_of(t));
	run_set_integer(ti, t_type_info, 2, type_info_flags_of_type(t));
	run_set_integer(ti, t_type_info, 3, id);

	Type *ut = nullptr;
	u8 *v = run_field_at(ti, t_type_info, 4, &ut);
	ut = base_type(ut);
	if (tag != nullptr) {
		*cast(void **)v = ti;
		i64 tag_index = union_variant_index_checked(ut, alloc_type_pointer(tag));
		i64 tag_offset = align_formula(ut->Union.variant_block_size, union_tag_size(ut));
		run_store(union_tag_type(ut), v + tag_offset, cast(u64)tag_index);
	}

	auto pointers = [](isize count) -> void ** {
		return cast(void **)run_alloc_permanent(count * gb_size_of(void *));
	};
	auto strings = [](isize count) -> u8 * {
		return run_alloc_permanent(count * run_size_of(t_string));
	};
	auto field_attributes = [](Slice<FieldAttribute> const *src, isize count) -> u8 * {
		if (count <= 0 || src == nullptr) {
			return nullptr;
		}
		i64 attribute_slice_size = 2*build_context.int_size;
		u8 *attributes = run_alloc_permanent(count * attribute_slice_size);
		i64 attribute_size = run_size_of(t_type_info_field_attribute);
		for (isize i = 0; i < count; i++) {
			Slice<FieldAttribute> list = src[i];
			if (list.count == 0) {
				continue;
			}
			u8 *data = run_alloc_permanent(list.count * attribute_size);
			for (isize j = 0; j < list.count; j++) {
				run_set_string(data + j*attribute_size, t_type_info_field_attribute, 0, list[j].name);
				run_set_string(data + j*attribute_size, t_type_info_field_attribute, 1, list[j].value);
			}
			*cast(void **)(attributes + i*attribute_slice_size) = data;
			*cast(isize *)(attributes + i*attribute_slice_size + build_context.int_size) = list.count;
		}
		return attributes;
	};

	switch (t->kind) {
	case Type_Named: {
		Entity *e = t->Named.type_name;
		String procedure = {};
		if (DeclInfo *decl = e->parent_proc_decl) {
			Entity *pe = decl->entity.load();
			if (pe != nullptr && pe->kind == Entity_Procedure) {
				procedure = pe->token.string;
			}
		}
		u8 *loc = run_alloc_permanent(run_size_of(t_source_code_location));
		run_write_location(loc, procedure, e->token.pos);
		run_set_string (ti, tag, 1, e->token.string);
		run_set_pointer(ti, tag, 2, run_type_info(t->Named.base));
		run_set_string (ti, tag, 3, e->pkg != nullptr ? e->pkg->name : String{});
		run_set_pointer(ti, tag, 4, loc);
		break;
	}
	case Type_Basic: {
		u32 flags = t->Basic.flags;
		u64 endianness = (flags & BasicFlag_EndianLittle) ? 1 : (flags & BasicFlag_EndianBig) ? 2 : 0;
		switch (t->Basic.kind) {
		case Basic_bool: case Basic_b8: case Basic_b16: case Basic_b32: case Basic_b64:
		case Basic_rune:
		case Basic_rawptr:
		case Basic_any:
		case Basic_typeid:
			break;
		case Basic_string: case Basic_cstring: case Basic_string16: case Basic_cstring16:
			run_set_integer(ti, tag, 1, t->Basic.kind == Basic_cstring || t->Basic.kind == Basic_cstring16);
			run_set_integer(ti, tag, 2, t->Basic.kind == Basic_string16 || t->Basic.kind == Basic_cstring16);
			break;
		default:
			if (flags & BasicFlag_Integer) {
				run_set_integer(ti, tag, 1, (flags & BasicFlag_Unsigned) == 0);
				run_set_integer(ti, tag, 2, endianness);
			} else if (flags & BasicFlag_Float) {
				run_set_integer(ti, tag, 1, endianness);
			}
			break;
		}
		break;
	}
	case Type_Pointer:
		run_set_pointer(ti, tag, 1, run_type_info(t->Pointer.elem));
		break;
	case Type_MultiPointer:
		run_set_pointer(ti, tag, 1, run_type_info(t->MultiPointer.elem));
		break;
	case Type_SoaPointer:
		run_set_pointer(ti, tag, 1, run_type_info(t->SoaPointer.elem));
		break;
	case Type_Array:
		run_set_pointer(ti, tag, 1, run_type_info(t->Array.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->Array.elem));
		run_set_integer(ti, tag, 3, cast(u64)t->Array.count);
		break;
	case Type_EnumeratedArray:
		run_set_pointer(ti, tag, 1, run_type_info(t->EnumeratedArray.elem));
		run_set_pointer(ti, tag, 2, run_type_info(t->EnumeratedArray.index));
		run_set_integer(ti, tag, 3, cast(u64)run_size_of(t->EnumeratedArray.elem));
		run_set_integer(ti, tag, 4, cast(u64)t->EnumeratedArray.count);
		run_set_integer(ti, tag, 5, cast(u64)exact_value_to_i64(*t->EnumeratedArray.min_value));
		run_set_integer(ti, tag, 6, cast(u64)exact_value_to_i64(*t->EnumeratedArray.max_value));
		run_set_integer(ti, tag, 7, t->EnumeratedArray.is_sparse);
		break;
	case Type_DynamicArray:
		run_set_pointer(ti, tag, 1, run_type_info(t->DynamicArray.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->DynamicArray.elem));
		break;
	case Type_FixedCapacityDynamicArray:
		run_set_pointer(ti, tag, 1, run_type_info(t->FixedCapacityDynamicArray.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->FixedCapacityDynamicArray.elem));
		run_set_integer(ti, tag, 3, cast(u64)t->FixedCapacityDynamicArray.capacity);
		run_set_integer(ti, tag, 4, cast(u64)type_offset_of(t, 1, nullptr));
		break;
	case Type_Slice:
		run_set_pointer(ti, tag, 1, run_type_info(t->Slice.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->Slice.elem));
		break;
	case Type_Proc:
		run_set_pointer(ti, tag, 1, t->Proc.params  != nullptr ? run_type_info(t->Proc.params)  : nullptr);
		run_set_pointer(ti, tag, 2, t->Proc.results != nullptr ? run_type_info(t->Proc.results) : nullptr);
		run_set_integer(ti, tag, 3, t->Proc.variadic);
		run_set_integer(ti, tag, 4, cast(u64)t->Proc.calling_convention);
		break;
	case Type_Tuple: {
		isize count = t->Tuple.variables.count;
		void **types = pointers(count);
		u8 *names = strings(count);
		for (isize i = 0; i < count; i++) {
			Entity *e = t->Tuple.variables[i];
			types[i] = run_type_info(e->type);
			run_write_string(names + i*run_size_of(t_string), e->token.string);
		}
		run_set_slice(ti, tag, 1, types, count);
		run_set_slice(ti, tag, 2, names, count);
		break;
	}
	case Type_Enum: {
		isize count = t->Enum.fields.count;
		u8 *names = strings(count);
		i64 *values = cast(i64 *)run_alloc_permanent(count * gb_size_of(i64));
		for (isize i = 0; i < count; i++) {
			run_write_string(names + i*run_size_of(t_string), t->Enum.fields[i]->token.string);
			values[i] = exact_value_to_i64(t->Enum.fields[i]->Constant.value);
		}
		run_set_pointer(ti, tag, 1, run_type_info(t->Enum.base_type));
		run_set_slice(ti, tag, 2, names, count);
		run_set_slice(ti, tag, 3, values, count);
		run_set_pointer(ti, tag, 4, field_attributes(t->Enum.attributes, count));
		break;
	}
	case Type_Union: {
		isize count = t->Union.variants.count;
		void **variants = pointers(count);
		for (isize i = 0; i < count; i++) {
			variants[i] = run_type_info(t->Union.variants[i]);
		}
		run_set_slice(ti, tag, 1, variants, count);
		i64 tag_size = union_tag_size(t);
		if (tag_size > 0) {
			run_set_integer(ti, tag, 2, cast(u64)align_formula(t->Union.variant_block_size, tag_size));
			run_set_pointer(ti, tag, 3, run_type_info(union_tag_type(t)));
		}
		run_set_integer(ti, tag, 5, t->Union.custom_align != 0);
		run_set_integer(ti, tag, 6, t->Union.kind == UnionType_no_nil);
		run_set_integer(ti, tag, 7, t->Union.kind == UnionType_shared_nil);
		break;
	}
	case Type_Struct: {
		u64 flags = 0;
		if (t->Struct.is_packed)      flags |= 1<<0;
		if (t->Struct.is_raw_union)   flags |= 1<<1;
		if (t->Struct.is_all_or_none) flags |= 1<<2;
		if (t->Struct.custom_align)   flags |= 1<<3;
		run_set_integer(ti, tag, 7, flags);
		if (t->Struct.soa_kind != StructSoa_None) {
			run_set_integer(ti, tag, 8, cast(u64)t->Struct.soa_kind);
			run_set_integer(ti, tag, 9, cast(u64)t->Struct.soa_count);
			run_set_pointer(ti, tag, 10, run_type_info(t->Struct.soa_elem));
		}
		isize count = t->Struct.fields.count;
		if (count > 0) {
			type_set_offsets(t);
			void **types = pointers(count);
			u8 *names = strings(count);
			uintptr *offsets = cast(uintptr *)run_alloc_permanent(count * gb_size_of(uintptr));
			u8 *field_flags = run_alloc_permanent(count);
			u8 *tags = strings(count);
			for (isize i = 0; i < count; i++) {
				Entity *field = t->Struct.fields[i];
				types[i] = run_type_info(field->type);
				run_write_string(names + i*run_size_of(t_string), field->token.string);
				offsets[i] = t->Struct.is_raw_union ? 0 : cast(uintptr)t->Struct.offsets[i];
				u8 fflags = 0;
				if (field->flags & EntityFlag_Using)    fflags |= 1<<0;
				if (field->flags & EntityFlag_Subtype)  fflags |= 1<<1;
				if (field->flags & EntityFlag_SoaSplit) fflags |= 1<<2;
				field_flags[i] = fflags;
				if (t->Struct.tags != nullptr) {
					run_write_string(tags + i*run_size_of(t_string), t->Struct.tags[i]);
				}
			}
			run_set_pointer(ti, tag, 1, types);
			run_set_pointer(ti, tag, 2, names);
			run_set_pointer(ti, tag, 3, offsets);
			run_set_pointer(ti, tag, 4, field_flags);
			run_set_pointer(ti, tag, 5, tags);
			run_set_integer(ti, tag, 6, cast(u64)count);
			run_set_pointer(ti, tag, 12, field_attributes(t->Struct.attributes, count));
		}
		break;
	}
	case Type_Map:
		run_set_pointer(ti, tag, 1, run_type_info(t->Map.key));
		run_set_pointer(ti, tag, 2, run_type_info(t->Map.value));
		break;
	case Type_BitSet: {
		Type *underlying = t->BitSet.underlying != nullptr ? t->BitSet.underlying : bit_set_to_int(t);
		run_set_pointer(ti, tag, 1, run_type_info(t->BitSet.elem));
		run_set_pointer(ti, tag, 2, run_type_info(underlying));
		run_set_integer(ti, tag, 3, t->BitSet.underlying != nullptr);
		run_set_integer(ti, tag, 4, cast(u64)t->BitSet.lower);
		run_set_integer(ti, tag, 5, cast(u64)t->BitSet.upper);
		break;
	}
	case Type_SimdVector:
		run_set_pointer(ti, tag, 1, run_type_info(t->SimdVector.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->SimdVector.elem));
		run_set_integer(ti, tag, 3, cast(u64)t->SimdVector.count);
		break;
	case Type_Matrix:
		run_set_pointer(ti, tag, 1, run_type_info(t->Matrix.elem));
		run_set_integer(ti, tag, 2, cast(u64)run_size_of(t->Matrix.elem));
		run_set_integer(ti, tag, 3, cast(u64)matrix_type_stride_in_elems(t));
		run_set_integer(ti, tag, 4, cast(u64)t->Matrix.row_count);
		run_set_integer(ti, tag, 5, cast(u64)t->Matrix.column_count);
		run_set_integer(ti, tag, 6, t->Matrix.is_row_major);
		break;
	case Type_BitField: {
		run_set_pointer(ti, tag, 1, run_type_info(t->BitField.backing_type));
		isize count = t->BitField.fields.count;
		if (count > 0) {
			u8 *names = strings(count);
			void **types = pointers(count);
			uintptr *sizes = cast(uintptr *)run_alloc_permanent(count * gb_size_of(uintptr));
			uintptr *offsets = cast(uintptr *)run_alloc_permanent(count * gb_size_of(uintptr));
			u8 *tags = strings(count);
			uintptr offset = 0;
			for (isize i = 0; i < count; i++) {
				Entity *field = t->BitField.fields[i];
				run_write_string(names + i*run_size_of(t_string), field->token.string);
				types[i] = run_type_info(field->type);
				sizes[i] = t->BitField.bit_sizes[i];
				offsets[i] = offset;
				offset += sizes[i];
				if (t->BitField.tags != nullptr) {
					run_write_string(tags + i*run_size_of(t_string), t->BitField.tags[i]);
				}
			}
			run_set_pointer(ti, tag, 2, names);
			run_set_pointer(ti, tag, 3, types);
			run_set_pointer(ti, tag, 4, sizes);
			run_set_pointer(ti, tag, 5, offsets);
			run_set_pointer(ti, tag, 6, tags);
			run_set_integer(ti, tag, 7, cast(u64)count);
		}
		break;
	}
	}

	return ti;
}


gb_internal u8 *run_procedure_value(DeclInfo *decl) {
	if (u8 **found = map_get(&run_shared.procedure_values, decl)) {
		return *found;
	}
	if (run_current_lane.group != nullptr) {
		Entity *e = decl->entity.load();
		run_lane_miss(run_current_lane.node, "procedure value", e != nullptr ? e->token.string : str_lit("<literal>"));
		return nullptr;
	}
	u8 *value = run_alloc_permanent(1);
	map_set(&run_shared.procedure_values, decl, value);
	map_set(&run_shared.procedures, value, decl);
	return value;
}

gb_internal String run_link_name(Entity *e) {
	String name   = e->kind == Entity_Procedure ? e->Procedure.link_name   : e->Variable.link_name;
	String prefix = e->kind == Entity_Procedure ? e->Procedure.link_prefix : e->Variable.link_prefix;
	String suffix = e->kind == Entity_Procedure ? e->Procedure.link_suffix : e->Variable.link_suffix;
	if (name.len > 0) {
		return name;
	}
	return concatenate3_strings(permanent_allocator(), prefix, e->token.string, suffix);
}

// The C runtime's procedure for an LLVM intrinsic that core:math declares foreign, by the operation and its type:
// `llvm.sin.f64` is `sin`, `llvm.sin.f32` is `sinf`, `llvm.fmuladd.f64` is `fma`. Any other name is itself.
gb_internal String run_c_name_of_intrinsic(String name) {
	String prefix = str_lit("llvm.");
	if (!string_starts_with(name, prefix)) {
		return name;
	}
	String rest = substring(name, prefix.len, name.len);
	isize dot = string_index_byte(rest, '.');
	if (dot < 0) {
		return name;
	}
	String operation = substring(rest, 0, dot);
	String type = substring(rest, dot+1, rest.len);
	if (operation == "fmuladd") {
		operation = str_lit("fma");
	}
	if (type == "f64") {
		return operation;
	}
	if (type == "f32") {
		return concatenate_strings(permanent_allocator(), operation, str_lit("f"));
	}
	return name;
}

// From the dynamic library named as each of its foreign library's files, then those of the C runtime and the system
gb_internal u8 *run_foreign_address(Entity *e, Ast *at) {
	if (u8 **found = map_get(&run_shared.foreign, e)) {
		return *found;
	}
	if (run_current_lane.group != nullptr) {
		run_lane_miss(at, "foreign symbol", e->token.string);
		return nullptr;
	}
	char const *name = alloc_cstring(permanent_allocator(), run_c_name_of_intrinsic(run_link_name(e)));
	Entity *library = e->kind == Entity_Procedure ? e->Procedure.foreign_library : e->Variable.foreign_library;
	void *address = nullptr;
#if defined(GB_SYSTEM_WINDOWS)
	if (library != nullptr && library->kind == Entity_LibraryName) {
		for (String path : library->LibraryName.paths) {
			String file = remove_extension_from_path(last_path_element(path));
			HMODULE module = LoadLibraryA(alloc_cstring(temporary_allocator(), concatenate_strings(temporary_allocator(), file, str_lit(".dll"))));
			if (module != nullptr) {
				address = cast(void *)GetProcAddress(module, name);
				if (address != nullptr) {
					break;
				}
			}
		}
	}
	char const *fallbacks[] = {"ucrtbase.dll", "kernel32.dll", "ntdll.dll", "user32.dll"};
	for (isize i = 0; address == nullptr && i < gb_count_of(fallbacks); i++) {
		HMODULE module = LoadLibraryA(fallbacks[i]);
		if (module != nullptr) {
			address = cast(void *)GetProcAddress(module, name);
		}
	}
#else
	address = dlsym(RTLD_DEFAULT, name);
	if (address == nullptr && library != nullptr && library->kind == Entity_LibraryName) {
		for (String path : library->LibraryName.paths) {
			String file = remove_extension_from_path(last_path_element(path));
			char const *candidates[] = {
				alloc_cstring(temporary_allocator(), path),
				alloc_cstring(temporary_allocator(), concatenate_strings(temporary_allocator(), str_lit("lib"), concatenate_strings(temporary_allocator(), file, str_lit(".so")))),
				alloc_cstring(temporary_allocator(), concatenate_strings(temporary_allocator(), file, str_lit(".so"))),
			};
			for (isize c = 0; c < gb_count_of(candidates); c++) {
				void *module = dlopen(candidates[c], RTLD_NOW | RTLD_LOCAL);
				if (module != nullptr) {
					address = dlsym(module, name);
					if (address != nullptr) {
						break;
					}
				}
			}
			if (address != nullptr) {
				break;
			}
		}
	}
	char const *fallbacks[] = {"libc.so.6", "libm.so.6", "libpthread.so.0", "libdl.so.2"};
	for (isize i = 0; address == nullptr && i < gb_count_of(fallbacks); i++) {
		void *module = dlopen(fallbacks[i], RTLD_NOW | RTLD_LOCAL);
		if (module != nullptr) {
			address = dlsym(module, name);
		}
	}
#endif
	if (address == nullptr) {
		run_fail(at, "#run cannot find the foreign %s '%s' in a dynamic library", e->kind == Entity_Procedure ? "procedure" : "variable", name);
		return nullptr;
	}
	map_set(&run_shared.foreign, e, cast(u8 *)address);
	return cast(u8 *)address;
}

gb_internal u8 *run_procedure_of_entity(Entity *e, Ast *at) {
	if (e->Procedure.is_foreign) {
		return run_foreign_address(e, at);
	}
	if (e->decl_info == nullptr) {
		run_fail(at, "#run cannot run '%.*s', which has no declaration", LIT(e->token.string));
		return nullptr;
	}
	return run_procedure_value(e->decl_info);
}

gb_internal void run_constant(RunFrame *f, Type *t, ExactValue v, u8 *dst, Ast *at);

// Made when first used; for a global with an initializer that is not constant, the @(init) procedures of its
// package run after it, as they would after every global is initialized
gb_internal u8 *run_global(Entity *e, Ast *at) {
	RunLane *r = &run_current_lane;
	bool thread_local_variable = e->Variable.thread_local_model.len != 0;
	PtrMap<Entity *, u8 *> *globals = thread_local_variable ? &r->thread_locals : &run_shared.globals;
	if (u8 **found = map_get(globals, e)) {
		return *found;
	}
	if (e->Variable.is_foreign) {
		return run_foreign_address(e, at);
	}
	if (r->group != nullptr) {
		if (thread_local_variable) {
			if (u8 **initial = map_get(&run_shared.thread_local_initializers, e)) {
				isize size = run_size_of(e->type);
				u8 *data = cast(u8 *)gb_alloc_align(heap_allocator(), gb_max(size, 1), 16);
				memcpy(data, *initial, size);
				map_set(globals, e, data);
				return data;
			}
		}
		run_lane_miss(at, "global", e->token.string);
		return nullptr;
	}
	u8 *data = run_alloc_permanent(run_size_of(e->type));
	map_set(globals, e, data);
	DeclInfo *d = e->decl_info;
	Ast *init = d != nullptr ? d->init_expr : nullptr;
	if (init != nullptr && (e->flags & EntityFlag_Static) == 0) {
		RunFrame frame = run_make_frame();
		frame.context = r->context;
		r->permanent += 1;
		run_evaluate_to(&frame, init, e->type, data);
		r->permanent -= 1;
		array_free(&frame.locals);
		array_free(&frame.defers);
	}
	if (thread_local_variable) {
		isize size = run_size_of(e->type);
		u8 *initial = run_alloc_permanent(size);
		memcpy(initial, data, size);
		map_set(&run_shared.thread_local_initializers, e, initial);
	}
	if (e->pkg != nullptr) {
		run_initialize_package(e->pkg);
	}
	return data;
}

gb_internal bool run_has_init_attribute(DeclInfo *d) {
	if (d == nullptr) {
		return false;
	}
	for (Ast *attribute : d->attributes) {
		if (attribute->kind != Ast_Attribute) {
			continue;
		}
		for (Ast *elem : attribute->Attribute.elems) {
			Ast *name = elem->kind == Ast_FieldValue ? elem->FieldValue.field : elem;
			if (name->kind == Ast_Ident && name->Ident.token.string == "init") {
				return true;
			}
		}
	}
	return false;
}

gb_internal GB_COMPARE_PROC(run_entity_source_cmp) {
	Entity *x = *cast(Entity **)a;
	Entity *y = *cast(Entity **)b;
	return entity_source_order_cmp(x, y);
}

// The @(init) procedures of `pkg`, in source order
gb_internal void run_initialize_package(AstPackage *pkg) {
	RunLane *r = &run_current_lane;
	if (ptr_set_update(&run_shared.initialized, pkg)) {
		return;
	}
	auto inits = array_make<Entity *>(heap_allocator());
	defer (array_free(&inits));
	for (auto const &entry : pkg->scope->elements) {
		Entity *e = entry.value;
		if (e != nullptr && e->kind == Entity_Procedure && e->pkg == pkg && run_has_init_attribute(e->decl_info)) {
			array_add(&inits, e);
		}
	}
	gb_sort_array(inits.data, inits.count, run_entity_source_cmp);
	for (Entity *e : inits) {
		RunFrame frame = run_make_frame();
		frame.context = r->context;
		u8 *callee = run_procedure_of_entity(e, nullptr);
		if (callee == nullptr) {
			return;
		}
		Array<Type *> no_types = {};
		Array<u8 *> no_args = {};
		run_call(&frame, callee, e->type, nullptr, no_types, no_args, nullptr, nullptr);
		array_free(&frame.locals);
		array_free(&frame.defers);
		if (r->failed) {
			return;
		}
	}
}

gb_internal bool run_static_initializer(Ast *expr, AstPackage *pkg) {
	expr = unparen_expr(expr);
	if (expr->tav.mode == Addressing_Constant) return true;
	switch (expr->kind) {
	case Ast_CompoundLit: {
		Type *type = base_type(expr->tav.type);
		if (type == nullptr || type->kind != Type_Struct) return false;
		for (Ast *elem : expr->CompoundLit.elems) {
			if (elem->kind == Ast_FieldValue) elem = elem->FieldValue.value;
			if (!run_static_initializer(elem, pkg)) return false;
		}
		return true;
	}
	case Ast_SliceExpr: {
		ast_node(slice, SliceExpr, expr);
		if (slice->low != nullptr || slice->high != nullptr) return false;
		Entity *array = strip_entity_wrapping(entity_of_node(slice->expr));
		if (array == nullptr || array->kind != Entity_Variable || array->pkg != pkg ||
		    array->scope == nullptr || (array->scope->flags & (ScopeFlag_Pkg|ScopeFlag_File)) == 0 ||
		    !is_type_array(array->type) || (array->flags & EntityFlag_Static) != 0 ||
		    array->Variable.is_foreign || array->Variable.thread_local_model.len != 0) return false;
		Ast *init = array->decl_info != nullptr ? array->decl_info->init_expr : nullptr;
		return init == nullptr || init->tav.mode == Addressing_Constant;
	}
	default: return false;
	}
}

gb_internal bool run_can_prepare_global(Entity *entity, Ast *init) {
	AstPackage *pkg = entity->pkg;
	if (pkg == nullptr || !run_static_initializer(init, pkg)) return false;
	for (auto const &entry : pkg->scope->elements) {
		Entity *e = entry.value;
		if (e != nullptr && e->kind == Entity_Procedure && e->pkg == pkg && run_has_init_attribute(e->decl_info)) return false;
	}
	return true;
}

gb_internal u8 *run_local(RunFrame *f, Entity *e) {
	if (f->bytecode != nullptr) {
		return run_bytecode_local(f, e);
	}
	for (isize i = f->locals.count-1; i >= 0; i--) {
		if (f->locals[i].entity == e) {
			return f->locals[i].data;
		}
	}
	return nullptr;
}

gb_internal void run_bind(RunFrame *f, Entity *e, u8 *data) {
	for (isize i = f->locals.count-1; i >= 0; i--) {
		if (f->locals[i].entity == e) {
			f->locals[i].data = data;
			return;
		}
	}
	array_add(&f->locals, RunLocal{e, data});
}

// Zeroed, each time its declaration runs
gb_internal u8 *run_make_local(RunFrame *f, Entity *e) {
	u8 *data = run_local(f, e);
	if (data == nullptr) {
		data = run_alloc(e->type);
		array_add(&f->locals, RunLocal{e, data});
	} else {
		gb_zero_size(data, run_size_of(e->type));
	}
	return data;
}

// `lookup_field` once per key, which names one field of one type
gb_internal Selection run_lookup_field(void *key, Type *t, InternedString name) {
	if (Selection *sel = map_get(&run_shared.selections, key)) {
		return *sel;
	}
	RunLane *lane = &run_current_lane;
	if (lane->group != nullptr) {
		if (Selection *sel = map_get(&lane->selections, key)) {
			return *sel;
		}
		// Selection indices are discarded with this lane's scratch arena.
		Selection sel = {};
		sel.index.allocator = temporary_allocator();
		sel = lookup_field_with_selection(t, name, false, sel);
		map_set(&lane->selections, key, sel);
		return sel;
	}
	Selection sel = lookup_field(t, name, false);
	map_set(&run_shared.selections, key, sel);
	return sel;
}

gb_internal u8 *run_selection_address(u8 *base, Type *t, Selection const &sel, Ast *at) {
	if (sel.is_bit_field || sel.pseudo_field) {
		run_fail(at, "#run cannot run bit_field fields yet");
		return nullptr;
	}
	for (i32 index : sel.index) {
		Type *bt = base_type(t);
		if (bt->kind == Type_Pointer) {
			base = *cast(u8 **)base;
			if (base == nullptr) {
				run_fail(at, "#run dereferenced nil");
				return nullptr;
			}
			t = bt->Pointer.elem;
			bt = base_type(t);
		}
		Type *field = nullptr;
		// NOTE: a map's fields, as `allocator`, are those of its runtime.Raw_Map
		base += type_offset_of(bt->kind == Type_Map ? t_raw_map : bt, index, &field);
		t = bt->kind == Type_Array ? bt->Array.elem : field;
	}
	return base;
}

// An #soa struct holds one column per field of its element, `[N]T` when fixed and `[^]T` otherwise, then `__$len` when
// a slice, and `__$len`, `__$cap` and `allocator` when dynamic
gb_internal bool run_is_soa(Type *t) {
	Type *bt = base_type(t);
	return bt != nullptr && bt->kind == Type_Struct && bt->Struct.soa_kind != StructSoa_None;
}

gb_internal isize run_soa_column_count(Type *bt) {
	switch (bt->Struct.soa_kind) {
	case StructSoa_Slice:   return bt->Struct.fields.count - 1;
	case StructSoa_Dynamic: return bt->Struct.fields.count - 3;
	}
	return bt->Struct.fields.count;
}

gb_internal i64 run_soa_count(Type *bt, u8 *soa);

// The elements an #soa value's columns hold room for: its count, or its `__$cap` when dynamic
gb_internal i64 run_soa_capacity(Type *bt, u8 *soa) {
	if (bt->Struct.soa_kind != StructSoa_Dynamic) {
		return run_soa_count(bt, soa);
	}
	type_set_offsets(bt);
	return *cast(i64 *)(soa + bt->Struct.offsets[run_soa_column_count(bt) + 1]);
}

gb_internal i64 run_soa_count(Type *bt, u8 *soa) {
	if (bt->Struct.soa_kind == StructSoa_Fixed) {
		return bt->Struct.soa_count;
	}
	type_set_offsets(bt);
	return *cast(i64 *)(soa + bt->Struct.offsets[run_soa_column_count(bt)]);
}

gb_internal u8 *run_soa_element_field(Type *bt, u8 *soa, isize column, i64 index) {
	type_set_offsets(bt);
	Type *column_type = base_type(bt->Struct.fields[column]->type);
	u8 *column_data = soa + bt->Struct.offsets[column];
	if (column_type->kind == Type_Array) {
		return column_data + index * run_size_of(column_type->Array.elem);
	}
	return *cast(u8 **)column_data + index * run_size_of(column_type->MultiPointer.elem);
}

// Copies the element at index of the #soa value at soa, gathered from its columns, to dst
gb_internal bool run_soa_gather(Type *bt, u8 *soa, i64 index, u8 *dst, Ast *at) {
	Type *elem = base_type(bt->Struct.soa_elem);
	if (elem->kind != Type_Struct) {
		run_fail(at, "#run cannot read an #soa element of %s yet", type_to_string(bt->Struct.soa_elem));
		return false;
	}
	if (index < 0 || index >= run_soa_capacity(bt, soa)) {
		run_fail(at, "#run indexed %lld out of %lld", cast(long long)index, cast(long long)run_soa_capacity(bt, soa));
		return false;
	}
	type_set_offsets(elem);
	for (isize column = 0; column < run_soa_column_count(bt); column++) {
		gb_memmove(dst + elem->Struct.offsets[column], run_soa_element_field(bt, soa, column, index), run_size_of(elem->Struct.fields[column]->type));
	}
	return true;
}

gb_internal u8 *run_entity_address(RunFrame *f, Entity *e, Ast *expr) {
	if (e == nullptr) {
		run_fail(expr, "#run cannot run %s, which names nothing", expr_to_string(expr));
		return nullptr;
	}
	switch (e->kind) {
	case Entity_Variable: {
		if ((e->flags & EntityFlag_Using) && e->using_parent != nullptr) {
			Entity *parent = e->using_parent;
			u8 *base = run_entity_address(f, parent, expr);
			if (base == nullptr) {
				return nullptr;
			}
			Selection sel = run_lookup_field(e, parent->type, entity_interned_name(e));
			return run_selection_address(base, parent->type, sel, expr);
		}
		if (u8 *data = run_local(f, e)) {
			return data;
		}
		if (e->Variable.is_global || (e->flags & EntityFlag_Static)) {
			return run_global(e, expr);
		}
		run_fail(expr, "#run cannot find the variable '%.*s'", LIT(e->token.string));
		return nullptr;
	}
	case Entity_Constant: {
		Type *t = default_type(e->type);
		u8 *data = run_alloc(t);
		run_constant(f, t, e->Constant.value, data, expr);
		return data;
	}
	case Entity_Procedure: {
		u8 *data = run_alloc(gb_size_of(void *), gb_size_of(void *));
		*cast(u8 **)data = run_procedure_of_entity(e, expr);
		return data;
	}
	}
	run_fail(expr, "#run cannot run %s yet", expr_to_string(expr));
	return nullptr;
}


// The type of a value: a type is its typeid, and an expression without one is a comparison, whose untyped boolean is
// applied once checked
gb_internal Type *run_type_of(Ast *expr) {
	if (expr->tav.mode == Addressing_NoValue) {
		return nullptr;
	}
	if (expr->tav.mode == Addressing_Type) {
		return t_typeid;
	}
	Type *t = expr->tav.mode != Addressing_Invalid ? expr->tav.type : nullptr;
	if (t == nullptr) {
		return t_bool;
	}
	if (is_type_untyped(t) && !is_type_untyped_nil(t) && !is_type_untyped_uninit(t)) {
		return default_type(t);
	}
	return t;
}

gb_internal u64 run_exact_bits(ExactValue v) {
	v = exact_value_to_integer(v);
	if (v.kind != ExactValue_Integer) {
		return 0;
	}
	if (big_int_is_neg(&v.value_integer)) {
		return cast(u64)big_int_to_i64(&v.value_integer);
	}
	return big_int_to_u64(&v.value_integer);
}

gb_internal void run_store_big_integer(Type *t, u8 *dst, BigInt const *value);

// A constant string as a NUL-terminated cstring, made once per constant, as the backends put it in global data
gb_internal u8 *run_constant_text(String s) {
	RunConstantText *found = map_get(&run_shared.constant_texts, cast(void *)s.text);
	if (found != nullptr && found->len == s.len) {
		return cast(u8 *)found->data;
	}
	u8 *text = run_alloc_permanent(s.len+1);
	gb_memmove(text, s.text, s.len);
	if (found == nullptr) {
		if (run_current_lane.group == nullptr) map_set(&run_shared.constant_texts, cast(void *)s.text, RunConstantText{text, s.len, 0});
	}
	return text;
}

// A constant string as NUL-terminated UTF-16, and its count of u16 before the NUL, made once per constant
gb_internal u16 *run_constant_utf16(String s, isize *count) {
	RunConstantText *found = map_get(&run_shared.constant_texts_utf16, cast(void *)s.text);
	if (found != nullptr && found->len == s.len) {
		*count = found->count;
		return cast(u16 *)found->data;
	}
	u16 *buffer = cast(u16 *)run_alloc_permanent((s.len*2 + 1) * gb_size_of(u16));
	isize n = 0;
	String rest = s;
	while (rest.len > 0) {
		Rune c = 0;
		isize w = gb_utf8_decode(rest.text, rest.len, &c);
		rest.text += w;
		rest.len  -= w;
		if ((0 <= c && c < 0xd800) || (0xe000 <= c && c < 0x10000)) {
			buffer[n++] = cast(u16)c;
		} else if (0x10000 <= c && c <= 0x10ffff) {
			c -= 0x10000;
			buffer[n++] = cast(u16)(0xd800 + ((c>>10)&0x3ff));
			buffer[n++] = cast(u16)(0xdc00 + (c&0x3ff));
		} else {
			buffer[n++] = 0xfffd;
		}
	}
	buffer[n] = 0;
	if (found == nullptr) {
		if (run_current_lane.group == nullptr) {
			map_set(&run_shared.constant_texts_utf16, cast(void *)s.text, RunConstantText{buffer, s.len, n});
		}
	}
	*count = n;
	return buffer;
}

gb_internal isize run_utf16_length(u16 const *s) {
	isize n = 0;
	while (s != nullptr && s[n] != 0) {
		n += 1;
	}
	return n;
}

gb_internal void run_constant(RunFrame *f, Type *t, ExactValue v, u8 *dst, Ast *at) {
	isize size = run_size_of(t);
	gb_zero_size(dst, size);
	switch (v.kind) {
	case ExactValue_Invalid:
		return;
	case ExactValue_Compound: {
		Ast *node = unparen_expr(v.value_compound);
		if (node->kind == Ast_CompoundLit) {
			run_compound(f, t, node, dst);
		} else {
			run_evaluate_to(f, node, t, dst);
		}
		return;
	}
	case ExactValue_Procedure: {
		Ast *node = unparen_expr(v.value_procedure);
		u8 *value = nullptr;
		if (node->kind == Ast_ProcLit) {
			value = run_procedure_value(node->ProcLit.decl);
		} else if (Entity *e = strip_entity_wrapping(entity_of_node(node))) {
			value = run_procedure_of_entity(e, at);
		}
		*cast(u8 **)dst = value;
		return;
	}
	case ExactValue_Typeid:
		*cast(u64 *)dst = run_typeid(v.value_typeid);
		return;
	}

	Type *bt = core_type(t);
	if (is_type_any(bt)) {
		Type *vt = nullptr;
		switch (v.kind) {
		case ExactValue_Bool:    vt = t_bool;   break;
		case ExactValue_String:  vt = t_string; break;
		case ExactValue_Integer: vt = t_int;    break;
		case ExactValue_Float:   case ExactValue_Rational: vt = t_f64; break;
		}
		if (vt == nullptr) {
			run_fail(at, "#run cannot run a constant of type any yet");
			return;
		}
		u8 *data = run_alloc(vt);
		run_constant(f, vt, v, data, at);
		*cast(u8 **)dst = data;
		*cast(u64 *)(dst + 8) = run_typeid(vt);
		return;
	}
	if (is_type_cstring(bt)) {
		if (v.kind == ExactValue_String) {
			*cast(u8 **)dst = run_constant_text(v.value_string);
		} else {
			*cast(u64 *)dst = run_exact_bits(v);
		}
		return;
	}
	if (is_type_cstring16(bt) || is_type_string16(bt)) {
		if (v.kind == ExactValue_String16) {
			String16 string = v.value_string16;
			if (is_type_string16(bt)) {
				*cast(u16 **)dst = string.text;
				*cast(i64 *)(dst + 8) = string.len;
			} else {
				u16 *text = cast(u16 *)run_alloc_permanent((string.len+1)*gb_size_of(u16));
				memcpy(text, string.text, string.len*gb_size_of(u16));
				*cast(u16 **)dst = text;
			}
		} else if (v.kind == ExactValue_String) {
			isize count = 0;
			u16 *text = run_constant_utf16(v.value_string, &count);
			*cast(u16 **)dst = text;
			if (is_type_string16(bt)) {
				*cast(i64 *)(dst + 8) = count;
			}
		} else {
			*cast(u64 *)dst = run_exact_bits(v);
		}
		return;
	}
	if (is_type_string(bt)) {
		if (v.kind == ExactValue_String) {
			run_write_string(dst, v.value_string);
		} else {
			run_fail(at, "#run cannot run a constant of type %s yet", type_to_string(t));
		}
		return;
	}
	if (is_type_float(bt)) {
		if (!run_check_scalar(bt, at)) {
			return;
		}
		run_store_float(t, dst, exact_value_to_f64(v));
		return;
	}
	if (is_type_boolean(bt)) {
		run_store(t, dst, v.kind == ExactValue_Bool ? v.value_bool : run_exact_bits(v) != 0);
		return;
	}
	if (v.kind == ExactValue_Pointer) {
		*cast(u64 *)dst = cast(u64)v.value_pointer;
		return;
	}
	if (run_is_integral(bt)) {
		if (v.kind == ExactValue_Integer && run_size_of(bt) > 8) {
			run_store_big_integer(t, dst, &v.value_integer);
			return;
		}
		if (!run_check_scalar(bt, at)) {
			return;
		}
		run_store(t, dst, run_exact_bits(v));
		return;
	}
	if (bt->kind == Type_SimdVector || bt->kind == Type_Array || bt->kind == Type_EnumeratedArray) {
		// NOTE: a scalar constant broadcast to every element
		Type *elem = bt->kind == Type_SimdVector ? bt->SimdVector.elem : bt->kind == Type_Array ? bt->Array.elem : bt->EnumeratedArray.elem;
		i64 count = bt->kind == Type_SimdVector ? bt->SimdVector.count : bt->kind == Type_Array ? bt->Array.count : bt->EnumeratedArray.count;
		isize elem_size = run_size_of(elem);
		run_constant(f, elem, v, dst, at);
		for (i64 i = 1; i < count; i++) {
			gb_memmove(dst + i*elem_size, dst, elem_size);
		}
		return;
	}
	run_fail(at, "#run cannot run a constant of type %s yet", type_to_string(t));
}

gb_internal void run_cached_constant(RunFrame *f, Ast *expr, Type *type, u8 *dst) {
	RunLane *r = &run_current_lane;
	RunConstantBytes **head = map_get(&run_shared.constant_bytes, expr);
	for (RunConstantBytes *p = head != nullptr ? *head : nullptr; p != nullptr; p = p->next) {
		if (p->type == type) {
			gb_memmove(dst, p->data, run_size_of(type));
			return;
		}
	}
	RunConstantBytes *p = gb_alloc_item(heap_allocator(), RunConstantBytes);
	p->type = type;
	p->data = run_alloc_permanent(run_size_of(type));
	p->next = head != nullptr ? *head : nullptr;
	r->permanent += 1;
	run_constant(f, type, expr->tav.value(), p->data, expr);
	r->permanent -= 1;
	if (run_current_lane.group == nullptr) map_set(&run_shared.constant_bytes, expr, p);
	gb_memmove(dst, p->data, run_size_of(type));
}

gb_internal bool run_is_nil(Type *t, u8 *p) {
	Type *bt = base_type(t);
	if (bt->kind == Type_Union) {
		if (is_type_union_maybe_pointer(bt)) {
			return *cast(void **)p == nullptr;
		}
		i64 tag_size = union_tag_size(bt);
		if (tag_size == 0) {
			return true;
		}
		u8 *tag = p + align_formula(bt->Union.variant_block_size, tag_size);
		return run_load(union_tag_type(bt), tag) == 0;
	}
	if (is_type_any(bt)) {
		return *cast(void **)p == nullptr;
	}
	isize size = run_size_of(t);
	for (isize i = 0; i < size; i++) {
		if (p[i] != 0) {
			return false;
		}
	}
	return true;
}

// The type of the variant `p` holds, nullptr when nil
gb_internal Type *run_union_variant(Type *t, u8 *p) {
	Type *bt = base_type(t);
	if (is_type_union_maybe_pointer(bt)) {
		return *cast(void **)p != nullptr ? bt->Union.variants[0] : nullptr;
	}
	i64 tag_size = union_tag_size(bt);
	if (tag_size == 0) {
		return nullptr;
	}
	i64 tag = cast(i64)run_load(union_tag_type(bt), p + align_formula(bt->Union.variant_block_size, tag_size));
	if (bt->Union.kind == UnionType_no_nil) {
		return tag < bt->Union.variants.count ? bt->Union.variants[tag] : nullptr;
	}
	return tag > 0 && tag <= bt->Union.variants.count ? bt->Union.variants[tag-1] : nullptr;
}

gb_internal void run_convert(RunFrame *f, Type *to, u8 *dst, Type *from, u8 *src, Ast *at) {
	isize size = run_size_of(to);
	if (from == nullptr || is_type_untyped_nil(from) || is_type_untyped_uninit(from)) {
		gb_zero_size(dst, size);
		return;
	}
	if (is_type_untyped(from)) {
		from = default_type(from);
	}
	Type *tb = base_type(to);
	Type *fb = base_type(from);
	if (are_types_identical(tb, fb)) {
		gb_memmove(dst, src, size);
		return;
	}
	if (is_type_any(tb)) {
		if (is_type_any(fb)) {
			gb_memmove(dst, src, size);
			return;
		}
		u8 *data = run_alloc(from);
		gb_memmove(data, src, run_size_of(from));
		*cast(u8 **)dst = data;
		*cast(u64 *)(dst + 8) = run_typeid(from);
		return;
	}
	if (tb->kind == Type_Union) {
		if (!union_is_variant_of(tb, from)) {
			run_fail(at, "#run cannot convert %s to %s yet", type_to_string(from), type_to_string(to));
			return;
		}
		gb_zero_size(dst, size);
		if (tb->Union.kind == UnionType_shared_nil && run_is_nil(from, src)) {
			// NOTE: a #shared_nil union is nil for the nil of any variant
			return;
		}
		gb_memmove(dst, src, run_size_of(from));
		if (!is_type_union_maybe_pointer(tb)) {
			i64 tag_size = union_tag_size(tb);
			run_store(union_tag_type(tb), dst + align_formula(tb->Union.variant_block_size, tag_size), cast(u64)union_variant_index_checked(tb, from));
		}
		return;
	}
	if (tb->kind == Type_SimdVector && fb->kind != Type_SimdVector) {
		Type *elem = tb->SimdVector.elem;
		isize elem_size = run_size_of(elem);
		run_convert(f, elem, dst, from, src, at);
		for (i64 i = 1; i < tb->SimdVector.count; i++) {
			gb_memmove(dst + i*elem_size, dst, elem_size);
		}
		return;
	}
	if (check_is_assignable_to_using_subtype(from, to)) {
		Selection sel = {};
		sel.index.allocator = heap_allocator();
		defer (array_free(&sel.index));
		if (!lookup_subtype_polymorphic_selection(to, from, &sel) || sel.entity == nullptr) {
			run_fail(at, "#run cannot convert %s to %s yet", type_to_string(from), type_to_string(to));
			return;
		}
		if (is_type_pointer(from) && is_type_pointer(to) && *cast(u8 **)src == nullptr) {
			// NOTE: a nil pointer converts to nil, as the backends offset it without a load
			*cast(u8 **)dst = nullptr;
			return;
		}
		u8 *field = run_selection_address(src, from, sel, at);
		if (field == nullptr) {
			return;
		}
		Type *field_type = sel.entity->type;
		if (are_types_identical(to, field_type)) {
			gb_memmove(dst, field, size);
		} else if (is_type_pointer(to) && are_types_identical(type_deref(to), field_type)) {
			*cast(u8 **)dst = field;
		} else if (is_type_pointer(field_type) && are_types_identical(type_deref(field_type), to)) {
			u8 *referenced = *cast(u8 **)field;
			if (referenced == nullptr) {
				run_fail(at, "#run dereferenced nil");
				return;
			}
			gb_memmove(dst, referenced, size);
		} else {
			run_fail(at, "#run cannot convert %s to %s yet", type_to_string(from), type_to_string(to));
		}
		return;
	}
	Type *tc = core_type(to);
	Type *fc = core_type(from);
	if (is_type_float(tc) || is_type_float(fc)) {
		if (!run_check_scalar(tc, at) || !run_check_scalar(fc, at)) {
			return;
		}
		if (is_type_float(tc) && is_type_float(fc)) {
			run_store_float(to, dst, run_load_float(from, src));
		} else if (is_type_float(tc)) {
			u64 v = run_load(from, src);
			run_store_float(to, dst, run_is_signed(from) ? cast(f64)cast(i64)v : cast(f64)v);
		} else {
			f64 x = run_load_float(from, src);
			u64 v = 0;
			if (x == x) {
				if (run_is_signed(to)) {
					v = (x >= -9.2233720368547758e18 && x < 9.2233720368547758e18) ? cast(u64)cast(i64)x : 0;
				} else {
					v = (x > -1.0 && x < 1.8446744073709552e19) ? cast(u64)x : 0;
				}
			}
			run_store(to, dst, v);
		}
		return;
	}
	if (run_is_integral(tc) && run_is_integral(fc)) {
		if (run_is_integer_128(tc) || run_is_integer_128(fc)) {
			u64 low = 0, high = 0;
			run_load_128(from, src, &low, &high);
			run_store_128(to, dst, low, high);
			return;
		}
		if (!run_check_scalar(tc, at) || !run_check_scalar(fc, at)) {
			return;
		}
		run_store(to, dst, run_load(from, src));
		return;
	}
	if (is_type_string(tc) && is_type_cstring(fc)) {
		char const *s = *cast(char const **)src;
		run_write_string(dst, make_string(cast(u8 *)s, s != nullptr ? gb_strlen(s) : 0));
		return;
	}
	if (is_type_string16(tc) && is_type_cstring16(fc)) {
		u16 *s = *cast(u16 **)src;
		isize len = 0;
		while (s != nullptr && s[len] != 0) {
			len += 1;
		}
		*cast(u16 **)dst = s;
		*cast(i64 *)(dst + 8) = len;
		return;
	}
	bool to_cstring = is_type_cstring(tc) || is_type_cstring16(tc);
	bool from_cstring = is_type_cstring(fc) || is_type_cstring16(fc);
	if ((to_cstring || from_cstring) &&
	    (to_cstring || is_type_pointer(tc) || is_type_multi_pointer(tc) || is_type_rawptr(tc) || is_type_uintptr(tc)) &&
	    (from_cstring || is_type_pointer(fc) || is_type_multi_pointer(fc) || is_type_rawptr(fc) || is_type_uintptr(fc))) {
		*cast(u8 **)dst = *cast(u8 **)src;
		return;
	}
	if (run_size_of(to) == run_size_of(from) &&
	    ((is_type_string(tc) && is_type_u8_slice(fc)) || (is_type_u8_slice(tc) && is_type_string(fc)))) {
		gb_memmove(dst, src, size);
		return;
	}
	run_fail(at, "#run cannot convert %s to %s yet", type_to_string(from), type_to_string(to));
}

gb_internal void run_evaluate_to(RunFrame *f, Ast *expr, Type *type, u8 *dst) {
	if (run_stopped(f)) {
		return;
	}
	if (type == nullptr) {
		Type *t = run_type_of(expr);
		u8 *tmp = run_alloc(t);
		run_evaluate(f, expr, tmp);
		return;
	}
	Type *tb = base_type(type);
	if (expr->tav.mode == Addressing_Constant && !is_type_any(tb) && tb->kind != Type_Union) {
		run_cached_constant(f, expr, type, dst);
		return;
	}
	Type *from = run_type_of(expr);
	if (from != nullptr && are_types_identical(base_type(from), tb)) {
		run_evaluate(f, expr, dst);
		return;
	}
	u8 *tmp = run_alloc(from);
	run_evaluate(f, expr, tmp);
	run_convert(f, type, dst, from, tmp, expr);
}

gb_internal i64 run_evaluate_integer(RunFrame *f, Ast *expr) {
	Type *t = run_type_of(expr);
	u8 tmp[16] = {};
	if (run_size_of(t) > 8) {
		run_fail(expr, "#run cannot run 128-bit indices");
		return 0;
	}
	run_evaluate(f, expr, tmp);
	return cast(i64)run_load(t, tmp);
}

gb_internal bool run_evaluate_bool(RunFrame *f, Ast *expr) {
	u8 b = 0;
	run_evaluate_to(f, expr, t_bool, &b);
	return b != 0;
}

// The length and data of what is indexed, sliced or iterated
gb_internal isize run_sequence(Type *t, u8 *p, u8 **data, Type **elem) {
	Type *bt = base_type(t);
	switch (bt->kind) {
	case Type_Basic:
		if (is_type_cstring(bt)) {
			*data = *cast(u8 **)p;
			*elem = t_u8;
			return *data != nullptr ? gb_strlen(cast(char const *)*data) : 0;
		}
		if (is_type_cstring16(bt)) {
			*data = *cast(u8 **)p;
			*elem = t_u16;
			return run_utf16_length(*cast(u16 **)p);
		}
		*data = *cast(u8 **)p;
		*elem = is_type_string16(bt) ? t_u16 : t_u8;
		return *cast(isize *)(p + build_context.int_size);
	case Type_Array:
		*data = p;
		*elem = bt->Array.elem;
		return cast(isize)bt->Array.count;
	case Type_EnumeratedArray:
		*data = p;
		*elem = bt->EnumeratedArray.elem;
		return cast(isize)bt->EnumeratedArray.count;
	case Type_Slice:
		*data = *cast(u8 **)p;
		*elem = bt->Slice.elem;
		return *cast(isize *)(p + build_context.int_size);
	case Type_DynamicArray:
		*data = *cast(u8 **)p;
		*elem = bt->DynamicArray.elem;
		return *cast(isize *)(p + build_context.int_size);
	case Type_FixedCapacityDynamicArray:
		*data = p;
		*elem = bt->FixedCapacityDynamicArray.elem;
		return *cast(isize *)(p + type_offset_of(bt, 1, nullptr));
	}
	return -1;
}

// Whether a bit set holds bit `bit`, its element less the set's lower bound; bit `i` is bit `i%8` of byte `i/8`
gb_internal bool run_bit_set_has(Type *t, u8 *p, i64 bit) {
	return bit >= 0 && bit < 8*run_size_of(t) && (p[bit/8] & (1u << (bit%8))) != 0;
}

// `op` on two bit sets, where `+` is the union and `-` the difference
gb_internal void run_bit_set_arithmetic(TokenKind op, Type *t, u8 *a, u8 *b, u8 *dst, Ast *at) {
	isize size = run_size_of(t);
	for (isize i = 0; i < size; i++) {
		switch (op) {
		case Token_Add: case Token_Or:     dst[i] = a[i] | b[i];             break;
		case Token_Sub: case Token_AndNot: dst[i] = a[i] & cast(u8)~b[i];    break;
		case Token_And:                    dst[i] = a[i] & b[i];             break;
		case Token_Xor:                    dst[i] = a[i] ^ b[i];             break;
		default:
			run_fail(at, "#run cannot run %.*s on bit sets", LIT(token_strings[op]));
			return;
		}
	}
}

// Equality, subset (`<=`, `<`) and superset (`>=`, `>`) of two bit sets
gb_internal bool run_bit_set_compare(TokenKind op, Type *t, u8 *a, u8 *b) {
	bool equal      = true;
	bool a_within_b = true;
	bool b_within_a = true;
	isize size = run_size_of(t);
	for (isize i = 0; i < size; i++) {
		equal      &= a[i] == b[i];
		a_within_b &= (a[i] & ~b[i]) == 0;
		b_within_a &= (b[i] & ~a[i]) == 0;
	}
	switch (op) {
	case Token_CmpEq: return equal;
	case Token_NotEq: return !equal;
	case Token_LtEq:  return a_within_b;
	case Token_Lt:    return a_within_b && !equal;
	case Token_GtEq:  return b_within_a;
	case Token_Gt:    return b_within_a && !equal;
	}
	return false;
}

// An integer constant as the `size_of(t)` bytes of its two's complement, as an integer or bit set of `t` holds it
gb_internal void run_store_big_integer(Type *t, u8 *dst, BigInt const *value) {
	isize size = run_size_of(t);
	BigInt zero = big_int_make_u64(0);
	BigInt v = {};
	big_int_add(&v, value, &zero);
	if (big_int_is_neg(&v)) {
		BigInt one = big_int_make_u64(1);
		BigInt bits = big_int_make_u64(cast(u64)(8*size));
		BigInt modulus = {};
		big_int_shl(&modulus, &one, &bits);
		big_int_add_eq(&v, &modulus);
		big_int_dealloc(&modulus);
	}
	BigInt word_bits = big_int_make_u64(64);
	for (isize i = 0; i < size; i += 8) {
		u64 word = big_int_to_u64(&v);
		gb_memmove(dst + i, &word, gb_min(cast(isize)8, size - i));
		big_int_shr(&v, &v, &word_bits);
	}
	big_int_dealloc(&v);
}

// `~x` of a bit set: `mask &~ x`, the mask holding every element of its type, which clears the bits of no element
gb_internal void run_bit_set_complement(Type *t, u8 *x, u8 *dst) {
	ExactValue mask = exact_bit_set_all_set_mask(t);
	isize size = run_size_of(t);
	u8 *m = run_alloc(size, 1);
	run_store_big_integer(t, m, &mask.value_integer);
	for (isize i = 0; i < size; i++) {
		dst[i] = m[i] & cast(u8)~x[i];
	}
}

// NOTE: a map is the runtime's Raw_Map, worked by the runtime's own procedures, interpreted; its Map_Info holds
// hashers and equality procedures of this compiler, which those procedures call natively. A key hashes as
// runtime.default_hasher_fixed hashes its bytes.
gb_internal u64 run_map_hash_fold(u64 x, u64 y) {
	u64 high = 0;
	u64 low = _umul128(x, y, &high);
	return low ^ high;
}

gb_internal u64 run_map_hash_bytes(u8 const *p, isize n, u64 seed) {
	u64 const K0 = 0x9e3779b97f4a7c15ull;
	u64 const K1 = 0xbf58476d1ce4e5b9ull;
	u64 h = cast(u64)n;
	if (n >= 8) {
		for (isize i = 0; i+8 <= n; i += 8) {
			u64 word = 0;
			gb_memmove(&word, p + i, 8);
			h = run_map_hash_fold(h ^ word, K0);
		}
		if (n % 8 != 0) {
			u64 word = 0;
			gb_memmove(&word, p + n - 8, 8);
			h = run_map_hash_fold(h ^ word, K0);
		}
	} else if (n >= 4) {
		u32 low = 0;
		u32 high = 0;
		gb_memmove(&low, p, 4);
		gb_memmove(&high, p + n - 4, 4);
		h = run_map_hash_fold(h ^ (cast(u64)low | cast(u64)high << 32), K0);
	} else if (n > 0) {
		h = run_map_hash_fold(h ^ (cast(u64)p[0] | cast(u64)p[n/2] << 8 | cast(u64)p[n-1] << 16), K0);
	}
	h = run_map_hash_fold(h ^ seed, K1);
	h &= ~(1ull << 63);
	return h | cast(u64)(h == 0);
}

gb_internal u64 run_map_hash_string(void *key, u64 seed) {
	String s = *cast(String *)key;
	return run_map_hash_bytes(s.text, s.len, seed);
}

gb_internal bool run_map_equal_string(void *a, void *b) {
	String x = *cast(String *)a;
	String y = *cast(String *)b;
	return x.len == y.len && (x.len == 0 || gb_memcompare(x.text, y.text, x.len) == 0);
}

gb_internal u64 run_map_hash_cstring(void *key, u64 seed) {
	char const *s = *cast(char const **)key;
	return run_map_hash_bytes(cast(u8 const *)s, s != nullptr ? gb_strlen(s) : 0, seed);
}

gb_internal bool run_map_equal_cstring(void *a, void *b) {
	char const *x = *cast(char const **)a;
	char const *y = *cast(char const **)b;
	if (x == nullptr || y == nullptr) {
		return x == y;
	}
	return gb_strcmp(x, y) == 0;
}

template <isize N> gb_internal u64 run_map_hash_simple(void *key, u64 seed) {
	return run_map_hash_bytes(cast(u8 const *)key, N, seed);
}

template <isize N> gb_internal bool run_map_equal_simple(void *a, void *b) {
	return gb_memcompare(a, b, N) == 0;
}

// The Map_Cell_Info of t, as the backends lay it out
gb_internal u8 *run_map_cell_info(Type *t) {
	if (u8 **found = map_get(&run_shared.map_cell_infos, t)) {
		return *found;
	}
	if (run_current_lane.group != nullptr) {
		run_lane_miss(run_current_lane.node, "map cell type");
		return nullptr;
	}
	i64 cell_size = 0;
	i64 per_cell = 0;
	map_cell_size_and_len(t, &cell_size, &per_cell);
	u8 *info = run_alloc_permanent(run_size_of(t_map_cell_info));
	u64 *fields = cast(u64 *)info;
	fields[0] = cast(u64)run_size_of(t);
	fields[1] = cast(u64)run_align_of(t);
	fields[2] = cast(u64)cell_size;
	fields[3] = cast(u64)per_cell;
	map_set(&run_shared.map_cell_infos, t, info);
	return info;
}

// The Map_Info of map_type, nullptr when its key has no hasher here
gb_internal u8 *run_map_info(Type *map_type, Ast *at) {
	Type *mt = base_type(map_type);
	if (u8 **found = map_get(&run_shared.map_infos, mt)) {
		return *found;
	}
	if (run_current_lane.group != nullptr) {
		run_lane_miss(at, "map type");
		return nullptr;
	}
	Type *key = base_type(mt->Map.key);
	void *hasher = nullptr;
	void *equal = nullptr;
	if (is_type_cstring(key)) {
		hasher = cast(void *)run_map_hash_cstring;
		equal  = cast(void *)run_map_equal_cstring;
	} else if (is_type_string(key) && !is_type_string16(key) && !is_type_cstring16(key)) {
		hasher = cast(void *)run_map_hash_string;
		equal  = cast(void *)run_map_equal_string;
	} else if (is_type_simple_compare(key)) {
		switch (run_size_of(key)) {
		case 1:  hasher = cast(void *)run_map_hash_simple<1>;  equal = cast(void *)run_map_equal_simple<1>;  break;
		case 2:  hasher = cast(void *)run_map_hash_simple<2>;  equal = cast(void *)run_map_equal_simple<2>;  break;
		case 4:  hasher = cast(void *)run_map_hash_simple<4>;  equal = cast(void *)run_map_equal_simple<4>;  break;
		case 8:  hasher = cast(void *)run_map_hash_simple<8>;  equal = cast(void *)run_map_equal_simple<8>;  break;
		case 12: hasher = cast(void *)run_map_hash_simple<12>; equal = cast(void *)run_map_equal_simple<12>; break;
		case 16: hasher = cast(void *)run_map_hash_simple<16>; equal = cast(void *)run_map_equal_simple<16>; break;
		case 24: hasher = cast(void *)run_map_hash_simple<24>; equal = cast(void *)run_map_equal_simple<24>; break;
		case 32: hasher = cast(void *)run_map_hash_simple<32>; equal = cast(void *)run_map_equal_simple<32>; break;
		}
	}
	if (hasher == nullptr) {
		run_fail(at, "#run cannot use a map whose key is %s yet", type_to_string(mt->Map.key));
		return nullptr;
	}
	u8 *info = run_alloc_permanent(run_size_of(t_map_info));
	void **fields = cast(void **)info;
	fields[0] = run_map_cell_info(mt->Map.key);
	fields[1] = run_map_cell_info(mt->Map.value);
	fields[2] = hasher;
	fields[3] = equal;
	map_set(&run_shared.map_infos, mt, info);
	return info;
}

gb_internal Entity *run_runtime_procedure(char const *name) {
	Entity *e = scope_lookup_current(global_checker_ptr.load()->info.runtime_package->scope, string_interner_insert(make_string_c(name)));
	GB_ASSERT_MSG(e != nullptr && e->kind == Entity_Procedure, "%s", name);
	return e;
}

// The hash of the key at key in the map at m, as runtime.map_seed seeds it
gb_internal u64 run_map_hash(u8 *info, u8 *m, u8 *key) {
	u64 data = *cast(u64 *)m & ~cast(u64)63;
	u64 seed = run_map_hash_fold(data, 0x94d049bb133111ebull);
	auto hasher = cast(u64 (*)(void *, u64))(cast(void **)info)[2];
	return hasher(key, seed);
}

// The value of the key at key in the map at m, nullptr when it holds none
gb_internal u8 *run_map_get(RunFrame *f, Type *map_type, u8 *m, u8 *key, Ast *at) {
	u8 *info = run_map_info(map_type, at);
	if (info == nullptr) {
		return nullptr;
	}
	u64 hash = run_map_hash(info, m, key);
	Entity *e = run_runtime_procedure("__dynamic_map_get");
	u8 *args[4] = {cast(u8 *)&m, cast(u8 *)&info, cast(u8 *)&hash, cast(u8 *)&key};
	u8 *value = nullptr;
	Array<Type *> no_types = {};
	Array<u8 *> no_args = {};
	run_call(f, run_procedure_of_entity(e, at), e->type, args, no_types, no_args, cast(u8 *)&value, at);
	return value;
}

// The value of the key at key in the map at m, inserted as zero when it holds none, as a write to `m[key]` makes it
gb_internal u8 *run_map_get_or_insert(RunFrame *f, Type *map_type, u8 *m, u8 *key, Ast *at) {
	u8 *value = run_map_get(f, map_type, m, key, at);
	if (value != nullptr || run_stopped(f)) {
		return value;
	}
	u8 *info = run_map_info(map_type, at);
	u64 hash = run_map_hash(info, m, key);
	u8 *zero = run_alloc(base_type(map_type)->Map.value);
	Entity *e = run_runtime_procedure("__dynamic_map_set");
	if (!run_check_body(e->decl_info, at)) {
		return nullptr;
	}
	u8 *args[6] = {cast(u8 *)&m, cast(u8 *)&info, cast(u8 *)&hash, cast(u8 *)&key, cast(u8 *)&zero, nullptr};
	Type *results = base_type(e->type)->Proc.results;
	u8 *result = run_alloc(results);
	Array<Type *> no_types = {};
	Array<u8 *> no_args = {};
	run_call(f, run_procedure_of_entity(e, at), e->type, args, no_types, no_args, result, at);
	if (run_stopped(f)) {
		return nullptr;
	}
	value = *cast(u8 **)result;
	if (value == nullptr) {
		run_fail(at, "#run could not insert into the map %s", expr_to_string(at));
	}
	return value;
}

// The map an index expression indexes, and its address, through a pointer when it is one; false when it is no map
gb_internal bool run_map_of_index(RunFrame *f, Ast *indexed, Type **map_type, u8 **m) {
	ast_node(ie, IndexExpr, indexed);
	Type *t = run_type_of(ie->expr);
	bool through_pointer = is_type_pointer(t);
	Type *mt = through_pointer ? type_deref(t) : t;
	if (base_type(mt)->kind != Type_Map) {
		return false;
	}
	*map_type = mt;
	*m = nullptr;
	if (through_pointer) {
		run_evaluate(f, ie->expr, cast(u8 *)m);
		if (*m == nullptr && !run_stopped(f)) {
			run_fail(indexed, "#run dereferenced nil");
		}
	} else {
		*m = run_lvalue_address(f, ie->expr);
	}
	return true;
}

gb_internal u8 *run_map_key(RunFrame *f, Type *map_type, Ast *key_expr) {
	Type *key_type = base_type(map_type)->Map.key;
	u8 *key = run_alloc(key_type);
	run_evaluate_to(f, key_expr, key_type, key);
	return key;
}

// The address of a key and of a value of the cell at index of the map at m, false when that cell holds none
gb_internal bool run_map_cell(Type *map_type, u8 *m, u64 index, u8 **key, u8 **value) {
	Type *mt = base_type(map_type);
	u64 data = *cast(u64 *)m;
	u64 capacity = data != 0 ? 1ull << (data & 63) : 0;
	if (index >= capacity) {
		return false;
	}
	auto cell = [](u8 *base, Type *t, u64 i) -> u8 * {
		i64 cell_size = 0;
		i64 per_cell = 0;
		map_cell_size_and_len(t, &cell_size, &per_cell);
		return base + (i / cast(u64)per_cell) * cast(u64)cell_size + (i % cast(u64)per_cell) * cast(u64)run_size_of(t);
	};
	u8 *ks = cast(u8 *)(data & ~cast(u64)63);
	u8 *vs = cell(ks, mt->Map.key, capacity);
	u64 *hs = cast(u64 *)cell(vs, mt->Map.value, capacity);
	u64 hash = hs[index];
	if (hash == 0 || (hash >> 63) != 0) {
		return false;
	}
	*key = cell(ks, mt->Map.key, index);
	*value = cell(vs, mt->Map.value, index);
	return true;
}

// The address of `soa[i].field` in its column, when indexed is an #soa `soa[i]`; false when it is not
gb_internal bool run_soa_field_address(RunFrame *f, Ast *expr, Ast *indexed, u8 **p) {
	ast_node(ie, IndexExpr, indexed);
	Type *t = run_type_of(ie->expr);
	bool through_pointer = is_type_pointer(t);
	Type *bt = base_type(through_pointer ? type_deref(t) : t);
	if (!run_is_soa(bt)) {
		return false;
	}
	*p = nullptr;
	u8 *soa = nullptr;
	if (through_pointer) {
		run_evaluate(f, ie->expr, cast(u8 *)&soa);
	} else {
		soa = run_address(f, ie->expr);
	}
	i64 index = run_evaluate_integer(f, ie->index);
	if (run_stopped(f)) {
		return true;
	}
	if (soa == nullptr) {
		run_fail(indexed, "#run dereferenced nil");
		return true;
	}
	if (index < 0 || index >= run_soa_capacity(bt, soa)) {
		run_fail(indexed, "#run indexed %lld out of %lld", cast(long long)index, cast(long long)run_soa_capacity(bt, soa));
		return true;
	}
	Type *elem = bt->Struct.soa_elem;
	Selection sel = run_lookup_field(expr, elem, expr->SelectorExpr.selector->Ident.interned);
	if (sel.entity == nullptr || sel.index.count == 0 || base_type(elem)->kind != Type_Struct) {
		run_fail(expr, "#run cannot find the field %s", expr_to_string(expr));
		return true;
	}
	u8 *field = run_soa_element_field(bt, soa, sel.index[0], index);
	if (sel.index.count == 1) {
		*p = field;
		return true;
	}
	Selection rest = sel;
	rest.index.data += 1;
	rest.index.count -= 1;
	*p = run_selection_address(field, base_type(elem)->Struct.fields[sel.index[0]]->type, rest, expr);
	return true;
}

gb_internal u8 *run_index_address(RunFrame *f, Ast *expr) {
	ast_node(ie, IndexExpr, expr);
	{
		// NOTE: the value in a map, or a zero for a key it does not hold; `run_lvalue_address` inserts it to write it
		Type *map_type = nullptr;
		u8 *m = nullptr;
		if (run_map_of_index(f, expr, &map_type, &m)) {
			if (m == nullptr || run_stopped(f)) {
				return nullptr;
			}
			u8 *key = run_map_key(f, map_type, ie->index);
			if (run_stopped(f)) {
				return nullptr;
			}
			u8 *value = run_map_get(f, map_type, m, key, expr);
			if (value == nullptr && !run_stopped(f)) {
				value = run_alloc(base_type(map_type)->Map.value);
			}
			return value;
		}
	}
	Type *t = run_type_of(ie->expr);
	u8 *base = nullptr;
	if (is_type_pointer(t)) {
		run_evaluate(f, ie->expr, cast(u8 *)&base);
		if (base == nullptr) {
			run_fail(expr, "#run dereferenced nil");
			return nullptr;
		}
		t = type_deref(t);
	}
	Type *bt = base_type(t);
	if (bt->kind == Type_MultiPointer) {
		u8 *p = nullptr;
		if (base != nullptr) {
			p = *cast(u8 **)base;
		} else {
			run_evaluate(f, ie->expr, cast(u8 *)&p);
		}
		i64 index = run_evaluate_integer(f, ie->index);
		return p + index * run_size_of(bt->MultiPointer.elem);
	}
	if (run_is_soa(bt)) {
		// NOTE: a copy of the element, for reading; `run_address` writes its fields in place, see `run_soa_field_address`
		u8 *soa = base != nullptr ? base : run_address(f, ie->expr);
		i64 index = run_evaluate_integer(f, ie->index);
		if (run_stopped(f)) {
			return nullptr;
		}
		u8 *element = run_alloc(bt->Struct.soa_elem);
		return run_soa_gather(bt, soa, index, element, expr) ? element : nullptr;
	}
	if (bt->kind == Type_Map || bt->kind == Type_Matrix || bt->kind == Type_SimdVector) {
		run_fail(expr, "#run cannot index %s yet", type_to_string(t));
		return nullptr;
	}
	if (base == nullptr) {
		base = run_address(f, ie->expr);
	}
	i64 index = run_evaluate_integer(f, ie->index);
	if (run_stopped(f)) {
		return nullptr;
	}
	if (bt->kind == Type_EnumeratedArray) {
		index -= exact_value_to_i64(*bt->EnumeratedArray.min_value);
	}
	u8 *data = nullptr;
	Type *elem = nullptr;
	isize count = run_sequence(t, base, &data, &elem);
	if (count < 0) {
		run_fail(expr, "#run cannot index %s yet", type_to_string(t));
		return nullptr;
	}
	if ((index < 0 || index >= count) && run_checks_bounds(f)) {
		run_fail(ie->index, "#run indexed out of range: %lld is not in 0..<%lld", cast(long long)index, cast(long long)count);
		return nullptr;
	}
	return data + index * run_size_of(elem);
}

gb_internal u8 *run_address(RunFrame *f, Ast *expr) {
	Type *t = run_type_of(expr);
	if (run_stopped(f)) {
		return run_alloc(t);
	}
	if (expr->tav.mode == Addressing_Type) {
		u8 *id = run_alloc(t_typeid);
		*cast(u64 *)id = run_typeid(expr->tav.type);
		return id;
	}
	u8 *p = nullptr;
	switch (expr->kind) {
	case Ast_ParenExpr:
		return run_address(f, expr->ParenExpr.expr);
	case Ast_Ident:
		if (expr->tav.value().kind != ExactValue_Invalid) {
			break;
		}
		p = run_entity_address(f, entity_of_node(expr), expr);
		break;
	case Ast_Implicit:
		if (f->context == nullptr) {
			run_fail(expr, "#run used 'context' where there is none");
			break;
		}
		p = f->context;
		break;
	case Ast_SelectorExpr: {
		ast_node(se, SelectorExpr, expr);
		if (expr->tav.value().kind != ExactValue_Invalid || se->swizzle_count > 0) {
			break;
		}
		Entity *e = entity_of_node(se->selector);
		Ast *base_expr = unparen_expr(se->expr);
		if (base_expr->kind == Ast_Ident && entity_of_node(base_expr) != nullptr && entity_of_node(base_expr)->kind == Entity_ImportName) {
			p = run_entity_address(f, e, expr);
			break;
		}
		if (base_expr->kind == Ast_IndexExpr && run_soa_field_address(f, expr, base_expr, &p)) {
			break;
		}
		Type *bt = run_type_of(se->expr);
		u8 *base = run_address(f, se->expr);
		if (run_stopped(f)) {
			break;
		}
		if (is_type_pointer(bt)) {
			base = *cast(u8 **)base;
			if (base == nullptr) {
				run_fail(expr, "#run dereferenced nil");
				break;
			}
			bt = type_deref(bt);
		}
		Selection sel = run_lookup_field(expr, bt, se->selector->Ident.interned);
		if (sel.entity == nullptr) {
			run_fail(expr, "#run cannot find the field %s", expr_to_string(expr));
			break;
		}
		p = run_selection_address(base, bt, sel, expr);
		break;
	}
	case Ast_IndexExpr:
		p = run_index_address(f, expr);
		break;
	case Ast_DerefExpr:
		run_evaluate(f, expr->DerefExpr.expr, cast(u8 *)&p);
		if (p == nullptr && !run_stopped(f)) {
			run_fail(expr, "#run dereferenced nil");
		}
		break;
	case Ast_CompoundLit:
		p = run_alloc(t);
		run_compound(f, t, expr, p);
		return p;
	}
	if (p != nullptr) {
		return p;
	}
	p = run_alloc(t);
	switch (expr->kind) {
	case Ast_Ident: case Ast_Implicit: case Ast_SelectorExpr: case Ast_IndexExpr: case Ast_DerefExpr:
		if (expr->tav.value().kind != ExactValue_Invalid) {
			run_constant(f, t, expr->tav.value(), p, expr);
		} else if (expr->kind == Ast_SelectorExpr && expr->SelectorExpr.swizzle_count > 0) {
			run_evaluate(f, expr, p);
		}
		return p;
	}
	run_evaluate(f, expr, p);
	return p;
}

// `context`, copied before its first write in a scope, as a write lasts until the end of the scope
gb_internal u8 *run_lvalue_address(RunFrame *f, Ast *expr) {
	Ast *root = unparen_expr(expr);
	if (root->kind == Ast_IndexExpr) {
		Type *map_type = nullptr;
		u8 *m = nullptr;
		if (run_map_of_index(f, root, &map_type, &m)) {
			if (m == nullptr || run_stopped(f)) {
				return nullptr;
			}
			u8 *key = run_map_key(f, map_type, root->IndexExpr.index);
			if (run_stopped(f)) {
				return nullptr;
			}
			return run_map_get_or_insert(f, map_type, m, key, root);
		}
	}
	if (root->kind == Ast_IndexExpr && run_is_soa(type_deref(run_type_of(root->IndexExpr.expr)))) {
		run_fail(expr, "#run cannot write or take the address of a whole #soa element yet");
		return nullptr;
	}
	for (;;) {
		if (root->kind == Ast_SelectorExpr) {
			root = unparen_expr(root->SelectorExpr.expr);
		} else if (root->kind == Ast_IndexExpr) {
			if (is_type_pointer(run_type_of(root->IndexExpr.expr))) {
				break;
			}
			root = unparen_expr(root->IndexExpr.expr);
		} else {
			break;
		}
	}
	if (root->kind == Ast_Implicit && !f->context_owned) {
		u8 *copy = run_alloc(t_context);
		if (f->context != nullptr) {
			gb_memmove(copy, f->context, run_size_of(t_context));
		}
		f->context = copy;
		f->context_owned = true;
	}
	return run_address(f, expr);
}


gb_internal bool run_equal(Type *t, u8 *a, u8 *b, Ast *at) {
	Type *bt = base_type(t);
	switch (bt->kind) {
	case Type_Basic:
		if (is_type_string16(bt)) {
			u16 *x = *cast(u16 **)a;
			u16 *y = *cast(u16 **)b;
			i64 xn = *cast(i64 *)(a + 8);
			i64 yn = *cast(i64 *)(b + 8);
			return xn == yn && (xn == 0 || gb_memcompare(x, y, xn*gb_size_of(u16)) == 0);
		}
		if (is_type_cstring16(bt)) {
			u16 *x = *cast(u16 **)a;
			u16 *y = *cast(u16 **)b;
			if (x == y || x == nullptr || y == nullptr) {
				return x == y;
			}
			isize xn = run_utf16_length(x);
			isize yn = run_utf16_length(y);
			return xn == yn && (xn == 0 || gb_memcompare(x, y, xn*gb_size_of(u16)) == 0);
		}
		if (is_type_string(bt) && !is_type_cstring(bt)) {
			return run_string(a) == run_string(b);
		}
		if (is_type_cstring(bt)) {
			char const *x = *cast(char const **)a;
			char const *y = *cast(char const **)b;
			if (x == nullptr || y == nullptr) {
				return x == y;
			}
			return gb_strcmp(x, y) == 0;
		}
		if (is_type_float(bt)) {
			return run_load_float(t, a) == run_load_float(t, b);
		}
		if (is_type_any(bt)) {
			return gb_memcompare(a, b, run_size_of(t)) == 0;
		}
		break;
	case Type_Struct:
		if (bt->Struct.is_raw_union) {
			break;
		}
		type_set_offsets(bt);
		for (isize i = 0; i < bt->Struct.fields.count; i++) {
			i64 o = bt->Struct.offsets[i];
			if (!run_equal(bt->Struct.fields[i]->type, a + o, b + o, at)) {
				return false;
			}
		}
		return true;
	case Type_Array: {
		i64 size = run_size_of(bt->Array.elem);
		for (i64 i = 0; i < bt->Array.count; i++) {
			if (!run_equal(bt->Array.elem, a + i*size, b + i*size, at)) {
				return false;
			}
		}
		return true;
	}
	case Type_EnumeratedArray: {
		i64 size = run_size_of(bt->EnumeratedArray.elem);
		for (i64 i = 0; i < bt->EnumeratedArray.count; i++) {
			if (!run_equal(bt->EnumeratedArray.elem, a + i*size, b + i*size, at)) {
				return false;
			}
		}
		return true;
	}
	case Type_Union: {
		Type *va = run_union_variant(t, a);
		Type *vb = run_union_variant(t, b);
		if (va != vb) {
			return false;
		}
		return va == nullptr || run_equal(va, a, b, at);
	}
	case Type_Slice: case Type_DynamicArray: case Type_Map:
		return *cast(void **)a == *cast(void **)b;
	}
	return gb_memcompare(a, b, run_size_of(t)) == 0;
}

gb_internal int run_string_compare(String x, String y) {
	isize n = gb_min(x.len, y.len);
	int c = n > 0 ? gb_memcompare(x.text, y.text, n) : 0;
	if (c != 0) {
		return c;
	}
	return x.len < y.len ? -1 : x.len > y.len;
}

gb_internal bool run_order(TokenKind op, int c) {
	switch (op) {
	case Token_CmpEq: return c == 0;
	case Token_NotEq: return c != 0;
	case Token_Lt:    return c <  0;
	case Token_LtEq:  return c <= 0;
	case Token_Gt:    return c >  0;
	case Token_GtEq:  return c >= 0;
	}
	return false;
}

gb_internal bool run_compare(TokenKind op, Type *t, u8 *a, u8 *b, Ast *at) {
	Type *bt = core_type(t);
	if (is_type_bit_set(bt)) {
		return run_bit_set_compare(op, t, a, b);
	}
	if (op == Token_CmpEq || op == Token_NotEq) {
		bool equal = run_equal(t, a, b, at);
		return op == Token_CmpEq ? equal : !equal;
	}
	if (is_type_string(bt) && !is_type_cstring(bt) && !is_type_cstring16(bt)) {
		return run_order(op, run_string_compare(run_string(a), run_string(b)));
	}
	if (run_is_integer_128(bt)) {
		return run_compare_128(op, t, a, b);
	}
	if (!run_check_scalar(bt, at)) {
		return false;
	}
	if (is_type_float(bt)) {
		f64 x = run_load_float(t, a);
		f64 y = run_load_float(t, b);
		switch (op) {
		case Token_CmpEq: return x == y;
		case Token_NotEq: return x != y;
		case Token_Lt:    return x <  y;
		case Token_LtEq:  return x <= y;
		case Token_Gt:    return x >  y;
		case Token_GtEq:  return x >= y;
		}
		return false;
	}
	u64 x = run_load(t, a);
	u64 y = run_load(t, b);
	if (run_is_signed(t)) {
		i64 sx = cast(i64)x;
		i64 sy = cast(i64)y;
		return run_order(op, sx < sy ? -1 : sx > sy);
	}
	return run_order(op, x < y ? -1 : x > y);
}

// `op` on two values of `t`, the right one of `rt` for a shift
gb_internal void run_arithmetic(TokenKind op, Type *t, u8 *a, Type *rt, u8 *b, u8 *dst, Ast *at) {
	Type *bt = core_type(t);
	if (is_type_bit_set(bt)) {
		run_bit_set_arithmetic(op, t, a, b, dst, at);
		return;
	}
	if (run_is_integer_128(bt)) {
		if (!run_arithmetic_128(op, t, a, rt, b, dst, at)) {
			run_fail(at, "#run cannot run %.*s yet", LIT(token_strings[op]));
		}
		return;
	}
	if (!run_check_scalar(bt, at)) {
		return;
	}
	if (is_type_float(bt)) {
		f64 x = run_load_float(t, a);
		f64 y = run_load_float(t, b);
		f64 r = 0;
		switch (op) {
		case Token_Add: r = x + y; break;
		case Token_Sub: r = x - y; break;
		case Token_Mul: r = x * y; break;
		case Token_Quo: r = x / y; break;
		default:
			run_fail(at, "#run cannot run %.*s on floats", LIT(token_strings[op]));
			return;
		}
		run_store_float(t, dst, r);
		return;
	}
	u64 x = run_load(t, a);
	u64 y = run_load(rt, b);
	i64 bits = run_size_of(t)*8;
	bool is_signed = run_is_signed(t);
	u64 r = 0;
	switch (op) {
	case Token_Add:    r = x + y; break;
	case Token_Sub:    r = x - y; break;
	case Token_Mul:    r = x * y; break;
	case Token_And:    r = x & y; break;
	case Token_Or:     r = x | y; break;
	case Token_Xor:    r = x ^ y; break;
	case Token_AndNot: r = x & ~y; break;
	case Token_Shl:    r = y >= cast(u64)bits ? 0 : x << y; break;
	case Token_Shr:
		if (is_signed) {
			r = cast(u64)(cast(i64)x >> (y >= cast(u64)bits ? 63 : y));
		} else {
			r = y >= cast(u64)bits ? 0 : x >> y;
		}
		break;
	case Token_Quo: case Token_Mod: case Token_ModMod: {
		if (y == 0) {
			run_fail(at, "#run divided by zero");
			return;
		}
		if (is_signed) {
			i64 sx = cast(i64)x;
			i64 sy = cast(i64)y;
			if (sy == -1) {
				r = op == Token_Quo ? cast(u64)0 - x : 0;
				break;
			}
			i64 q = sx / sy;
			i64 m = sx % sy;
			if (op == Token_ModMod && m != 0 && ((m < 0) != (sy < 0))) {
				m += sy;
			}
			r = cast(u64)(op == Token_Quo ? q : m);
		} else {
			if (bits < 64) {
				u64 mask = (1ull << bits) - 1;
				x &= mask;
				y &= mask;
			}
			r = op == Token_Quo ? x / y : x % y;
		}
		break;
	}
	default:
		run_fail(at, "#run cannot run %.*s yet", LIT(token_strings[op]));
		return;
	}
	run_store(t, dst, r);
}

gb_internal void run_binary(RunFrame *f, Ast *expr, u8 *dst) {
	ast_node(be, BinaryExpr, expr);
	TokenKind op = be->op.kind;
	if (op == Token_CmpAnd || op == Token_CmpOr) {
		bool x = run_evaluate_bool(f, be->left);
		bool r = op == Token_CmpAnd ? (x && run_evaluate_bool(f, be->right)) : (x || run_evaluate_bool(f, be->right));
		run_store(run_type_of(expr), dst, r);
		return;
	}
	Type *lt = run_type_of(be->left);
	Type *rt = run_type_of(be->right);
	if (op == Token_in || op == Token_not_in) {
		Type *set = base_type(rt);
		if (set->kind == Type_Map || (is_type_pointer(rt) && base_type(type_deref(rt))->kind == Type_Map)) {
			Type *map_type = is_type_pointer(rt) ? type_deref(rt) : rt;
			u8 *m = nullptr;
			if (is_type_pointer(rt)) {
				run_evaluate(f, be->right, cast(u8 *)&m);
			} else {
				m = run_alloc(rt);
				run_evaluate(f, be->right, m);
			}
			u8 *key = run_map_key(f, map_type, be->left);
			if (run_stopped(f)) {
				return;
			}
			if (m == nullptr) {
				run_fail(expr, "#run dereferenced nil");
				return;
			}
			bool found = run_map_get(f, map_type, m, key, expr) != nullptr;
			run_store(run_type_of(expr), dst, op == Token_in ? found : !found);
			return;
		}
		if (set->kind != Type_BitSet) {
			run_fail(expr, "#run cannot run 'in' on %s yet", type_to_string(rt));
			return;
		}
		i64 element = run_evaluate_integer(f, be->left);
		u8 *s = run_alloc(rt);
		run_evaluate(f, be->right, s);
		bool found = run_bit_set_has(rt, s, element - set->BitSet.lower);
		run_store(run_type_of(expr), dst, op == Token_in ? found : !found);
		return;
	}
	switch (op) {
	case Token_CmpEq: case Token_NotEq: case Token_Lt: case Token_LtEq: case Token_Gt: case Token_GtEq: {
		Type *t = lt;
		if (lt == nullptr || is_type_untyped_nil(lt)) {
			t = rt;
		}
		u8 *a = run_alloc(t);
		u8 *b = run_alloc(t);
		run_evaluate_to(f, be->left, t, a);
		run_evaluate_to(f, be->right, t, b);
		if (run_stopped(f)) {
			return;
		}
		bool r = false;
		if ((op == Token_CmpEq || op == Token_NotEq) && (is_type_untyped_nil(lt) || is_type_untyped_nil(rt))) {
			r = run_is_nil(t, is_type_untyped_nil(lt) ? b : a) == (op == Token_CmpEq);
		} else {
			r = run_compare(op, t, a, b, expr);
		}
		run_store(run_type_of(expr), dst, r);
		return;
	}
	}
	Type *t = run_type_of(expr);
	u8 *a = run_alloc(t);
	run_evaluate_to(f, be->left, t, a);
	bool is_shift = op == Token_Shl || op == Token_Shr;
	Type *bt = is_shift ? rt : t;
	u8 *b = run_alloc(bt);
	run_evaluate_to(f, be->right, bt, b);
	if (run_stopped(f)) {
		return;
	}
	run_arithmetic(op, t, a, bt, b, dst, expr);
}

gb_internal void run_unary(RunFrame *f, Ast *expr, u8 *dst) {
	ast_node(ue, UnaryExpr, expr);
	Type *t = run_type_of(expr);
	switch (ue->op.kind) {
	case Token_And: {
		Ast *operand = unparen_expr(ue->expr);
		u8 *p = nullptr;
		if (is_type_tuple(t)) {
			// NOTE: `ptr, ok := &u.(T)` and `ptr, ok := &m[key]`: nil and false when u holds no T or m no key
			bool ok = false;
			if (operand->kind == Ast_TypeAssertion) {
				Type *target = run_type_of(operand);
				Type *from = run_type_of(operand->TypeAssertion.expr);
				u8 *u = run_address(f, operand->TypeAssertion.expr);
				if (run_stopped(f)) {
					return;
				}
				if (is_type_any(from)) {
					p = *cast(u8 **)u;
					ok = *cast(u64 *)(u + 8) == run_typeid(target) && p != nullptr;
				} else {
					Type *variant = run_union_variant(from, u);
					ok = variant != nullptr && are_types_identical(variant, target);
					p = u;
				}
			} else {
				Type *map_type = nullptr;
				u8 *m = nullptr;
				if (operand->kind != Ast_IndexExpr || !run_map_of_index(f, operand, &map_type, &m)) {
					run_fail(expr, "#run cannot run %s yet", expr_to_string(expr));
					return;
				}
				if (run_stopped(f)) {
					return;
				}
				if (m != nullptr) {
					u8 *key = run_map_key(f, map_type, operand->IndexExpr.index);
					p = run_stopped(f) ? nullptr : run_map_get(f, map_type, m, key, operand);
					if (run_stopped(f)) {
						return;
					}
				}
				ok = p != nullptr;
			}
			Type *tuple = base_type(t);
			*cast(u8 **)(dst + type_offset_of(tuple, 0, nullptr)) = ok ? p : nullptr;
			run_store(tuple->Tuple.variables[1]->type, dst + type_offset_of(tuple, 1, nullptr), ok);
			return;
		}
		if (operand->kind == Ast_CompoundLit) {
			Type *ct = run_type_of(operand);
			p = run_alloc(ct);
			run_compound(f, ct, operand, p);
		} else {
			p = run_lvalue_address(f, operand);
		}
		*cast(u8 **)dst = p;
		return;
	}
	case Token_Add:
		run_evaluate_to(f, ue->expr, t, dst);
		return;
	case Token_Not:
		run_store(t, dst, !run_evaluate_bool(f, ue->expr));
		return;
	case Token_Sub: case Token_Xor: {
		u8 *x = run_alloc(t);
		run_evaluate_to(f, ue->expr, t, x);
		if (run_stopped(f)) {
			return;
		}
		if (is_type_bit_set(core_type(t))) {
			run_bit_set_complement(t, x, dst);
			return;
		}
		if (run_is_integer_128(t)) {
			u64 low = 0, high = 0;
			run_load_128(t, x, &low, &high);
			if (ue->op.kind == Token_Sub) {
				low = ~low + 1;
				high = ~high + (low == 0);
			} else {
				low = ~low;
				high = ~high;
			}
			run_store_128(t, dst, low, high);
			return;
		}
		if (!run_check_scalar(core_type(t), expr)) {
			return;
		}
		if (is_type_float(core_type(t))) {
			run_store_float(t, dst, -run_load_float(t, x));
		} else if (ue->op.kind == Token_Sub) {
			run_store(t, dst, cast(u64)0 - run_load(t, x));
		} else {
			run_store(t, dst, ~run_load(t, x));
		}
		return;
	}
	}
	run_fail(expr, "#run cannot run %.*s yet", LIT(token_strings[ue->op.kind]));
}


gb_internal void run_compound_element(RunFrame *f, Type *elem, i64 min_index, u8 *dst, Ast *e, i64 *index, i64 count, Ast *at) {
	if (e->kind == Ast_FieldValue) {
		ast_node(fv, FieldValue, e);
		Ast *key = unparen_expr(fv->field);
		i64 lo = 0;
		i64 hi = 0;
		if (key->kind == Ast_BinaryExpr && (key->BinaryExpr.op.kind == Token_RangeHalf || key->BinaryExpr.op.kind == Token_RangeFull || key->BinaryExpr.op.kind == Token_Ellipsis)) {
			lo = exact_value_to_i64(key->BinaryExpr.left->tav.value()) - min_index;
			hi = exact_value_to_i64(key->BinaryExpr.right->tav.value()) - min_index;
			if (key->BinaryExpr.op.kind == Token_RangeHalf) {
				hi -= 1;
			}
		} else {
			lo = hi = exact_value_to_i64(key->tav.value()) - min_index;
		}
		i64 size = run_size_of(elem);
		for (i64 i = lo; i <= hi; i++) {
			if (i < 0 || i >= count) {
				run_fail(at, "#run made a compound literal index out of range");
				return;
			}
			run_evaluate_to(f, fv->value, elem, dst + i*size);
		}
		*index = hi+1;
		return;
	}
	if (*index >= count) {
		run_fail(at, "#run made a compound literal index out of range");
		return;
	}
	run_evaluate_to(f, e, elem, dst + (*index)*run_size_of(elem));
	*index += 1;
}

gb_internal void run_compound(RunFrame *f, Type *t, Ast *expr, u8 *dst) {
	ast_node(cl, CompoundLit, expr);
	Type *bt = base_type(t);
	gb_zero_size(dst, run_size_of(t));
	switch (bt->kind) {
	case Type_Struct: {
		type_set_offsets(bt);
		for_array(i, cl->elems) {
			Ast *e = cl->elems[i];
			if (e->kind == Ast_FieldValue) {
				ast_node(fv, FieldValue, e);
				Selection sel = run_lookup_field(fv->field, t, fv->field->Ident.interned);
				if (sel.entity == nullptr || sel.indirect) {
					run_fail(e, "#run cannot run the field %s yet", expr_to_string(fv->field));
					return;
				}
				run_evaluate_to(f, fv->value, sel.entity->type, dst + type_offset_of_from_selection(t, sel));
			} else {
				Entity *field = bt->Struct.fields[i];
				run_evaluate_to(f, e, field->type, dst + (bt->Struct.is_raw_union ? 0 : bt->Struct.offsets[i]));
			}
		}
		return;
	}
	case Type_Basic: {
		if (!is_type_any(bt)) {
			break;
		}
		// NOTE: `any{data, id}`, or by the names `data` and `id`
		Type *field_types[2] = {t_rawptr, t_typeid};
		for_array(i, cl->elems) {
			Ast *e = cl->elems[i];
			isize index = i;
			if (e->kind == Ast_FieldValue) {
				ast_node(fv, FieldValue, e);
				index = fv->field->Ident.token.string == "data" ? 0 : 1;
				e = fv->value;
			}
			run_evaluate_to(f, e, field_types[index], dst + index*build_context.ptr_size);
		}
		return;
	}
	case Type_Array: {
		i64 index = 0;
		for (Ast *e : cl->elems) {
			run_compound_element(f, bt->Array.elem, 0, dst, e, &index, bt->Array.count, expr);
		}
		return;
	}
	case Type_SimdVector: {
		i64 index = 0;
		for (Ast *e : cl->elems) {
			run_compound_element(f, bt->SimdVector.elem, 0, dst, e, &index, bt->SimdVector.count, expr);
		}
		return;
	}
	case Type_EnumeratedArray: {
		i64 index = 0;
		i64 min_index = exact_value_to_i64(*bt->EnumeratedArray.min_value);
		for (Ast *e : cl->elems) {
			run_compound_element(f, bt->EnumeratedArray.elem, min_index, dst, e, &index, bt->EnumeratedArray.count, expr);
		}
		return;
	}
	case Type_Slice: {
		i64 count = cl->max_count;
		for (Ast *e : cl->elems) {
			count = gb_max(count, e->kind == Ast_FieldValue ? cast(i64)0 : cast(i64)cl->elems.count);
		}
		// NOTE: a constant literal's elements live as long as the program, as the backends put them in global data; a
		// literal of values lives in its call's stack
		isize bytes = cast(isize)(count * run_size_of(bt->Slice.elem));
		u8 *data = expr->tav.mode == Addressing_Constant ? run_alloc_permanent(bytes) : run_alloc(bytes, run_align_of(bt->Slice.elem));
		i64 index = 0;
		for (Ast *e : cl->elems) {
			run_compound_element(f, bt->Slice.elem, 0, data, e, &index, count, expr);
		}
		*cast(u8 **)dst = data;
		*cast(isize *)(dst + build_context.int_size) = cast(isize)count;
		return;
	}
	case Type_BitSet: {
		// NOTE: as `run_bit_set_has` reads them
		i64 bit_count = 8*run_size_of(t);
		for (Ast *e : cl->elems) {
			i64 bit = run_evaluate_integer(f, e) - bt->BitSet.lower;
			if (run_stopped(f)) {
				return;
			}
			if (bit < 0 || bit >= bit_count) {
				run_fail(e, "#run put %lld in %s, which holds 0..<%lld", cast(long long)(bit + bt->BitSet.lower), type_to_string(t), cast(long long)bit_count);
				return;
			}
			dst[bit/8] |= cast(u8)(1u << (bit%8));
		}
		return;
	}
	}
	run_fail(expr, "#run cannot run a compound literal of %s yet", type_to_string(t));
}


gb_internal bool run_check_body(DeclInfo *decl, Ast *at) {
	RunLane *r = &run_current_lane;
	ProcDeclInfo *pd = decl->proc;
	if (pd == nullptr) {
		run_fail(at, "#run cannot run a procedure without a body");
		return false;
	}
	Entity *e = decl->entity.load();
	String name = e != nullptr ? e->token.string : str_lit("a procedure literal");
	if (r->group != nullptr) {
		if (pd->proc_checked_state.load() == ProcCheckedState_Checked && pd->proc_info != nullptr) {
			return true;
		}
		run_lane_miss(at, "procedure body", name);
		return false;
	}
	for (;;) {
		switch (pd->proc_checked_state.load()) {
		case ProcCheckedState_Checked:
			return pd->proc_info != nullptr;
		case ProcCheckedState_InProgress:
			if (pd->checking_thread.load() == cast(i32)current_thread_index() + 1) {
				run_fail(at, "#run calls '%.*s' while its body is being checked", LIT(name));
				return false;
			}
			// Other checker threads defer bodies containing directives.
			yield_thread();
			continue;
		case ProcCheckedState_Unchecked: {
			i64 errors = error_thread_count();
			ProcInfo *pi = pd->queued_info.load();
			if (pi == nullptr && e != nullptr && e->state == EntityState_Unresolved) {
				// A procedure looked up by name can still have an unchecked declaration.
				Checker *c = global_checker_ptr.load();
				UntypedExprInfoMap entity_untyped = {};
				map_init(&entity_untyped);
				u64 check_start = build_context.show_timings && r->nesting == 1 ? time_stamp_time_now() : 0;
				check_single_global_entity(c, e, decl, &entity_untyped);
				if (check_start != 0) {
					r->check_ticks += time_stamp_time_now() - check_start;
				}
				run_apply_untyped(c, &entity_untyped);
				map_destroy(&entity_untyped);
				if (error_thread_count() != errors) {
					r->failed = true;
					return false;
				}
				pi = pd->queued_info.load();
			}
			if (pi == nullptr || pi->type == nullptr) {
				run_fail(at, "#run cannot run '%.*s', whose body is not checked", LIT(name));
				return false;
			}
			UntypedExprInfoMap untyped = {};
			map_init(&untyped);
			// A competing checker can claim the body. Retry until its checked state is published.
			u64 check_start = build_context.show_timings && r->nesting == 1 ? time_stamp_time_now() : 0;
			check_proc_info(global_checker_ptr.load(), pi, &untyped);
			if (check_start != 0) {
				r->check_ticks += time_stamp_time_now() - check_start;
			}
			map_destroy(&untyped);
			if (error_thread_count() != errors) {
				r->failed = true;
				return false;
			}
			if (pd->proc_checked_state.load() == ProcCheckedState_Unchecked) {
				yield_thread();
			}
			continue;
		}
		}
	}
}

#if defined(GB_SYSTEM_WINDOWS)
typedef u64 RunNativeInteger(...);
typedef f64 RunNativeFloat(...);

// Every argument as a double, which the variadic convention passes in both kinds of register
template <typename Proc>
gb_internal auto run_native_call(Proc *p, f64 const *a, isize n) -> decltype(p()) {
	switch (n) {
	case 0:  return p();
	case 1:  return p(a[0]);
	case 2:  return p(a[0], a[1]);
	case 3:  return p(a[0], a[1], a[2]);
	case 4:  return p(a[0], a[1], a[2], a[3]);
	case 5:  return p(a[0], a[1], a[2], a[3], a[4]);
	case 6:  return p(a[0], a[1], a[2], a[3], a[4], a[5]);
	case 7:  return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6]);
	case 8:  return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
	case 9:  return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8]);
	case 10: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9]);
	case 11: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]);
	case 12: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]);
	case 13: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12]);
	case 14: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13]);
	case 15: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14]);
	case 16: return p(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15]);
	}
	return p();
}

gb_internal bool run_in_register(Type *t) {
	i64 size = run_size_of(t);
	return size == 1 || size == 2 || size == 4 || size == 8;
}

gb_internal void run_native_argument(Type *t, u8 *value, f64 *slot, bool promote) {
	u64 bits = 0;
	if (is_type_float(t) && promote && run_size_of(t) == 4) {
		f64 x = run_load_float(t, value);
		gb_memmove(&bits, &x, 8);
	} else if (run_in_register(t)) {
		gb_memmove(&bits, value, run_size_of(t));
	} else {
		u8 *copy = run_alloc(t);
		gb_memmove(copy, value, run_size_of(t));
		bits = cast(u64)cast(uintptr)copy;
	}
	gb_memmove(slot, &bits, 8);
}

gb_internal void run_call_native(u8 *callee, TypeProc *pt, u8 **args, Array<Type *> const &vararg_types, Array<u8 *> const &varargs, u8 *dst, Ast *call) {
	if (pt->calling_convention == ProcCC_Odin) {
		run_fail(call, "#run could not resolve an indirect Odin procedure");
		return;
	}
	f64 a[16] = {};
	isize n = 0;
	Type *result = nullptr;
	if (pt->results != nullptr) {
		if (pt->results->Tuple.variables.count != 1) {
			run_fail(call, "#run cannot call a foreign procedure with more than one result");
			return;
		}
		result = pt->results->Tuple.variables[0]->type;
	}
	bool hidden_result = result != nullptr && !run_in_register(result);
	if (hidden_result) {
		u64 bits = cast(u64)cast(uintptr)dst;
		gb_memmove(&a[n++], &bits, 8);
	}
	if (pt->params != nullptr) {
		for_array(i, pt->params->Tuple.variables) {
			Entity *e = pt->params->Tuple.variables[i];
			if (e->kind != Entity_Variable || (pt->c_vararg && i == pt->variadic_index)) {
				continue;
			}
			if (n >= gb_count_of(a)) {
				run_fail(call, "#run cannot call a foreign procedure with more than 16 arguments");
				return;
			}
			run_native_argument(e->type, args[i], &a[n++], false);
		}
	}
	for_array(i, varargs) {
		if (n >= gb_count_of(a)) {
			run_fail(call, "#run cannot call a foreign procedure with more than 16 arguments");
			return;
		}
		run_native_argument(vararg_types[i], varargs[i], &a[n++], true);
	}
	if (result != nullptr && is_type_float(result) && !hidden_result) {
		f64 r = run_native_call(cast(RunNativeFloat *)callee, a, n);
		u64 bits = 0;
		gb_memmove(&bits, &r, 8);
		gb_memmove(dst, &bits, run_size_of(result));
	} else {
		u64 r = run_native_call(cast(RunNativeInteger *)callee, a, n);
		if (result != nullptr && !hidden_result) {
			gb_memmove(dst, &r, run_size_of(result));
		}
	}
}
#else
struct RunSysVCallState {
	void *callee;
	u64 gp[6];
	u64 fp[8];
	u64 n_fp;
	u64 const *stack_args;
	u64 n_stack;
	u64 out_rax;
	u64 out_rdx;
	u64 out_xmm0;
};

static_assert(offsetof(RunSysVCallState, callee) == 0, "callee offset");
static_assert(offsetof(RunSysVCallState, gp) == 8, "gp offset");
static_assert(offsetof(RunSysVCallState, fp) == 56, "fp offset");
static_assert(offsetof(RunSysVCallState, n_fp) == 120, "n_fp offset");
static_assert(offsetof(RunSysVCallState, stack_args) == 128, "stack_args offset");
static_assert(offsetof(RunSysVCallState, n_stack) == 136, "n_stack offset");
static_assert(offsetof(RunSysVCallState, out_rax) == 144, "out_rax offset");
static_assert(offsetof(RunSysVCallState, out_rdx) == 152, "out_rdx offset");
static_assert(offsetof(RunSysVCallState, out_xmm0) == 160, "out_xmm0 offset");

extern "C" void run_sysv_call_asm(RunSysVCallState *s);
__asm__(
	".text\n"
	".globl run_sysv_call_asm\n"
	".type run_sysv_call_asm, @function\n"
	"run_sysv_call_asm:\n"
	"pushq %rbp\n"
	"movq %rsp, %rbp\n"
	"pushq %r12\n"
	"pushq %r13\n"
	"movq %rdi, %r12\n"
	"movq 136(%r12), %rcx\n"
	"testq %rcx, %rcx\n"
	"jz 2f\n"
	"testq $1, %rcx\n"
	"jz 1f\n"
	"subq $8, %rsp\n"
	"1:\n"
	"movq 128(%r12), %r13\n"
	"3:\n"
	"decq %rcx\n"
	"pushq (%r13, %rcx, 8)\n"
	"testq %rcx, %rcx\n"
	"jnz 3b\n"
	"2:\n"
	"movq 0(%r12), %r11\n"
	"movsd 56(%r12), %xmm0\n"
	"movsd 64(%r12), %xmm1\n"
	"movsd 72(%r12), %xmm2\n"
	"movsd 80(%r12), %xmm3\n"
	"movsd 88(%r12), %xmm4\n"
	"movsd 96(%r12), %xmm5\n"
	"movsd 104(%r12), %xmm6\n"
	"movsd 112(%r12), %xmm7\n"
	"movq 120(%r12), %rax\n"
	"movq 8(%r12), %rdi\n"
	"movq 16(%r12), %rsi\n"
	"movq 24(%r12), %rdx\n"
	"movq 32(%r12), %rcx\n"
	"movq 40(%r12), %r8\n"
	"movq 48(%r12), %r9\n"
	"call *%r11\n"
	"movq %rax, 144(%r12)\n"
	"movq %rdx, 152(%r12)\n"
	"movsd %xmm0, 160(%r12)\n"
	"leaq -16(%rbp), %rsp\n"
	"popq %r13\n"
	"popq %r12\n"
	"popq %rbp\n"
	"ret\n"
	".size run_sysv_call_asm, .-run_sysv_call_asm\n"
);

gb_internal void run_call_native(u8 *callee, TypeProc *pt, u8 **args, Array<Type *> const &vararg_types, Array<u8 *> const &varargs, u8 *dst, Ast *call) {
	if (pt->calling_convention == ProcCC_Odin) {
		run_fail(call, "#run could not resolve an indirect Odin procedure");
		return;
	}
	Type *result = nullptr;
	if (pt->results != nullptr) {
		if (pt->results->Tuple.variables.count != 1) {
			run_fail(call, "#run cannot call a foreign procedure with more than one result");
			return;
		}
		result = pt->results->Tuple.variables[0]->type;
	}
	RunSysVCallState state = {};
	state.callee = cast(void *)callee;
	u64 stack_args[64] = {};
	isize n_gp = 0;
	isize n_fp = 0;
	isize n_stack = 0;

	bool hidden_result = result != nullptr && run_size_of(result) > 16;
	if (hidden_result) {
		state.gp[n_gp++] = cast(u64)cast(uintptr)dst;
	}

	auto push_arg = [&](Type *t, u8 *val, bool promote) -> bool {
		i64 size = run_size_of(t);
		if (is_type_float(t)) {
			u64 bits = 0;
			if (promote && size == 4) {
				f64 x = run_load_float(t, val);
				gb_memmove(&bits, &x, 8);
			} else {
				gb_memmove(&bits, val, size);
			}
			if (n_fp < 8) {
				state.fp[n_fp++] = bits;
			} else {
				if (n_stack >= gb_count_of(stack_args)) return false;
				stack_args[n_stack++] = bits;
			}
		} else if (size <= 8) {
			u64 bits = 0;
			if (size > 0) gb_memmove(&bits, val, size);
			if (n_gp < 6) {
				state.gp[n_gp++] = bits;
			} else {
				if (n_stack >= gb_count_of(stack_args)) return false;
				stack_args[n_stack++] = bits;
			}
		} else if (size <= 16) {
			u64 lo = 0, hi = 0;
			gb_memmove(&lo, val, 8);
			gb_memmove(&hi, val + 8, size - 8);
			if (n_gp + 2 <= 6) {
				state.gp[n_gp++] = lo;
				state.gp[n_gp++] = hi;
			} else {
				if (n_stack + 2 > gb_count_of(stack_args)) return false;
				stack_args[n_stack++] = lo;
				stack_args[n_stack++] = hi;
			}
		} else {
			isize words = (size + 7) / 8;
			if (n_stack + words > gb_count_of(stack_args)) return false;
			for (isize w = 0; w < words; w++) {
				u64 word = 0;
				isize rem = size - w * 8;
				gb_memmove(&word, val + w * 8, rem < 8 ? rem : 8);
				stack_args[n_stack++] = word;
			}
		}
		return true;
	};

	if (pt->params != nullptr) {
		for_array(i, pt->params->Tuple.variables) {
			Entity *e = pt->params->Tuple.variables[i];
			if (e->kind != Entity_Variable || (pt->c_vararg && i == pt->variadic_index)) {
				continue;
			}
			if (!push_arg(e->type, args[i], false)) {
				run_fail(call, "#run cannot call a foreign procedure with too many arguments");
				return;
			}
		}
	}
	for_array(i, varargs) {
		if (!push_arg(vararg_types[i], varargs[i], true)) {
			run_fail(call, "#run cannot call a foreign procedure with too many arguments");
			return;
		}
	}

	state.n_fp = cast(u64)n_fp;
	state.stack_args = stack_args;
	state.n_stack = cast(u64)n_stack;
	run_sysv_call_asm(&state);

	if (result != nullptr && !hidden_result) {
		i64 size = run_size_of(result);
		if (is_type_float(result)) {
			gb_memmove(dst, &state.out_xmm0, size);
		} else if (size <= 8) {
			gb_memmove(dst, &state.out_rax, size);
		} else {
			gb_memmove(dst, &state.out_rax, 8);
			gb_memmove(dst + 8, &state.out_rdx, size - 8);
		}
	}
}
#endif

gb_internal void run_call(RunFrame *f, u8 *callee, Type *type, u8 **args, Array<Type *> const &c_vararg_types, Array<u8 *> const &c_varargs, u8 *dst, Ast *call) {
	RunLane *r = &run_current_lane;
	if (callee == nullptr) {
		run_fail(call, "#run called a nil procedure");
		return;
	}
	DeclInfo **found = map_get(&run_shared.procedures, callee);
	if (found == nullptr) {
		run_call_native(callee, &base_type(type)->Proc, args, c_vararg_types, c_varargs, dst, call);
		return;
	}
	DeclInfo *decl = *found;
	if (RunLaneBuiltin kind = run_lane_builtin_kind(decl->entity.load())) {
		bool collective = kind == RunLaneBuiltin_Run || kind == RunLaneBuiltin_TryRun;
		bool assertion = kind == RunLaneBuiltin_Assertion;
		bool package_declarations = kind == RunLaneBuiltin_PackageDeclarations;
		u8 *a = collective || assertion || package_declarations || kind == RunLaneBuiltin_Broadcast ? args[0] : nullptr;
		u8 *b = collective || assertion || package_declarations ? args[1] : nullptr;
		u8 *c = assertion ? args[2] : nullptr;
		run_lane_builtin(kind, f->context, a, b, c, dst, call);
		return;
	}
	if (!run_check_body(decl, call)) {
		return;
	}
	ProcInfo *pi = decl->proc->proc_info;
	if (pi->body == nullptr) {
		run_fail(call, "#run cannot call a procedure without a body");
		return;
	}
	if (r->depth >= RUN_MAX_DEPTH) {
		run_fail(call, "#run called procedures more than %lld deep", cast(long long)RUN_MAX_DEPTH);
		return;
	}
	if (run_bytecode_call(f, decl, args, dst, call)) {
		return;
	}
	run_call_ast(f, decl, args, dst, call);
}

gb_internal void run_call_ast(RunFrame *f, DeclInfo *decl, u8 **args, u8 *dst, Ast *call) {
	RunLane *r = &run_current_lane;
	if (r->depth >= RUN_MAX_DEPTH) {
		run_fail(call, "#run called procedures more than %lld deep", cast(long long)RUN_MAX_DEPTH);
		return;
	}
	ProcInfo *pi = decl->proc->proc_info;
	TypeProc *pt = &base_type(pi->type)->Proc;
	r->depth += 1;
	isize mark = r->stack_used;

	RunFrame callee_frame = run_make_frame();
	RunFrame *g = &callee_frame;
	g->entity = decl->entity.load();
	g->context = pt->calling_convention == ProcCC_Odin ? f->context : nullptr;
	if (pt->params != nullptr) {
		for_array(i, pt->params->Tuple.variables) {
			Entity *e = pt->params->Tuple.variables[i];
			if (e->kind != Entity_Variable) {
				continue;
			}
			u8 *data = run_alloc(e->type);
			if (args != nullptr && args[i] != nullptr) {
				gb_memmove(data, args[i], run_size_of(e->type));
			}
			array_add(&g->locals, RunLocal{e, data});
		}
	}
	if (pt->results != nullptr) {
		g->results = pt->results;
		g->result_data = run_alloc(pt->results);
		if (pt->has_named_results) {
			g->return_data = run_alloc(pt->results);
		}
		for_array(i, pt->results->Tuple.variables) {
			Entity *e = pt->results->Tuple.variables[i];
			u8 *data = g->result_data + type_offset_of(pt->results, i, nullptr);
			array_add(&g->locals, RunLocal{e, data});
			// NOTE: a named result starts as its default, `(pow: u32 = 1)`
			if (e->kind == Entity_Variable) {
				ParameterValueKind kind = e->Variable.param_value.kind;
				if (kind == ParameterValue_Constant || kind == ParameterValue_Value) {
					run_default_argument(g, e, pt, call, data);
				}
			}
		}
	}
	RunFlow flow = run_statement(g, pi->body);
	if (flow != RunFlow_Error && !r->failed && dst != nullptr && g->results != nullptr) {
		u8 *result = g->return_data != nullptr ? g->return_data : g->result_data;
		if (g->results->Tuple.variables.count == 1) {
			gb_memmove(dst, result, run_size_of(g->results->Tuple.variables[0]->type));
		} else {
			gb_memmove(dst, result, run_size_of(g->results));
		}
	}
	array_free(&g->locals);
	array_free(&g->defers);
	run_release(mark);
	r->depth -= 1;
}

gb_internal void run_default_argument(RunFrame *f, Entity *param, TypeProc *pt, Ast *call, u8 *dst) {
	ParameterValue const &pv = param->Variable.param_value;
	if (pv.kind == ParameterValue_Location || pv.kind == ParameterValue_Expression) {
		RunDefaultBytes **head = map_get(&run_shared.default_bytes, call);
		for (RunDefaultBytes *p = head != nullptr ? *head : nullptr; p != nullptr; p = p->next) {
			if (p->param == param && p->caller == f->entity) {
				gb_memmove(dst, p->data, run_size_of(param->type));
				return;
			}
		}
		RunDefaultBytes *p = gb_alloc_item(heap_allocator(), RunDefaultBytes);
		p->param = param;
		p->caller = f->entity;
		p->data = run_alloc_permanent(run_size_of(param->type));
		p->next = head != nullptr ? *head : nullptr;
		if (pv.kind == ParameterValue_Location) {
			run_write_location(p->data, f->entity != nullptr ? f->entity->token.string : String{}, ast_token(call->CallExpr.proc).pos);
		} else {
			run_write_string(p->data, caller_expression_text(pv, pt, call));
		}
		if (run_current_lane.group == nullptr) map_set(&run_shared.default_bytes, call, p);
		gb_memmove(dst, p->data, run_size_of(param->type));
		return;
	}
	switch (pv.kind) {
	case ParameterValue_Invalid:
	case ParameterValue_Nil:
		return;
	case ParameterValue_Constant:
		if (pv.proc_entity != nullptr && is_type_proc(param->type)) {
			*cast(u8 **)dst = run_procedure_of_entity(pv.proc_entity, call);
		} else if (is_type_constant_type(param->type)) {
			run_constant(f, param->type, pv.value, dst, call);
		} else {
			Type *t = pv.original_ast_expr != nullptr ? type_of_expr(pv.original_ast_expr) : nullptr;
			if (t == nullptr) {
				run_constant(f, param->type, pv.value, dst, call);
			} else {
				t = default_type(t);
				u8 *tmp = run_alloc(t);
				run_constant(f, t, pv.value, tmp, call);
				run_convert(f, param->type, dst, t, tmp, call);
			}
		}
		return;
	case ParameterValue_Location:
		run_write_location(dst, f->entity != nullptr ? f->entity->token.string : String{}, ast_token(call->CallExpr.proc).pos);
		return;
	case ParameterValue_Value:
		run_evaluate_to(f, pv.ast_value, param->type, dst);
		return;
	case ParameterValue_Expression:
		run_write_string(dst, caller_expression_text(pv, pt, call));
		return;
	}
}

// What a variadic parameter is given, as a slice of its elements
gb_internal void run_variadic_slice(RunFrame *f, Type *slice_type, Array<Type *> const &types, Array<u8 *> const &values, isize from, u8 *dst) {
	Type *elem = base_type(slice_type)->Slice.elem;
	isize count = values.count - from;
	if (count <= 0) {
		return;
	}
	i64 size = run_size_of(elem);
	u8 *data = run_alloc(count * size, run_align_of(elem));
	for (isize i = 0; i < count; i++) {
		run_convert(f, elem, data + i*size, types[from+i], values[from+i], nullptr);
	}
	*cast(u8 **)dst = data;
	*cast(isize *)(dst + build_context.int_size) = count;
}

// The procedure that `@(deferred_in)`, `@(deferred_out)` and the like have a call of `e` defer to the end of the
// current scope, given the call's arguments, its results or both; by pointer, to a copy of each as it was
gb_internal void run_defer_procedure(RunFrame *f, Entity *e, TypeProc *pt, u8 **args, Type *result_type, u8 *result, Ast *call) {
	DeferredProcedureKind kind = e->Procedure.deferred_procedure.kind;
	Entity *deferred = e->Procedure.deferred_procedure.entity;
	bool by_ptr   = kind == DeferredProcedure_in_by_ptr || kind == DeferredProcedure_out_by_ptr || kind == DeferredProcedure_in_out_by_ptr;
	bool with_in  = kind == DeferredProcedure_in  || kind == DeferredProcedure_in_by_ptr  || kind == DeferredProcedure_in_out || kind == DeferredProcedure_in_out_by_ptr;
	bool with_out = kind == DeferredProcedure_out || kind == DeferredProcedure_out_by_ptr || kind == DeferredProcedure_in_out || kind == DeferredProcedure_in_out_by_ptr;

	auto value_types = array_make<Type *>(heap_allocator());
	auto values = array_make<u8 *>(heap_allocator());
	defer (array_free(&value_types));
	defer (array_free(&values));
	if (with_in && pt->params != nullptr) {
		for_array(i, pt->params->Tuple.variables) {
			Entity *pe = pt->params->Tuple.variables[i];
			if (pe->kind == Entity_Variable) {
				array_add(&value_types, pe->type);
				array_add(&values, args[i]);
			}
		}
	}
	if (with_out && result_type != nullptr) {
		if (is_type_tuple(result_type)) {
			for_array(i, result_type->Tuple.variables) {
				array_add(&value_types, result_type->Tuple.variables[i]->type);
				array_add(&values, result + type_offset_of(result_type, i, nullptr));
			}
		} else {
			array_add(&value_types, result_type);
			array_add(&values, result);
		}
	}

	TypeProc *dpt = &base_type(deferred->type)->Proc;
	isize count = dpt->params != nullptr ? dpt->params->Tuple.variables.count : 0;
	if (count != values.count) {
		run_fail(call, "#run cannot pass %td values to '%.*s', deferred by '%.*s', which takes %td", values.count, LIT(deferred->token.string), LIT(e->token.string), count);
		return;
	}
	u8 **deferred_args = cast(u8 **)run_alloc(gb_max(count, cast(isize)1) * gb_size_of(u8 *), gb_size_of(u8 *));
	for (isize i = 0; i < count; i++) {
		Type *param = dpt->params->Tuple.variables[i]->type;
		deferred_args[i] = run_alloc(param);
		if (by_ptr) {
			u8 *copy = run_alloc(value_types[i]);
			gb_memmove(copy, values[i], run_size_of(value_types[i]));
			*cast(u8 **)deferred_args[i] = copy;
		} else {
			run_convert(f, param, deferred_args[i], value_types[i], values[i], call);
		}
	}
	RunDefer d = {};
	d.procedure = run_procedure_of_entity(deferred, call);
	d.type      = deferred->type;
	d.args      = deferred_args;
	d.call      = call;
	array_add(&f->defers, d);
}

gb_internal void run_call_expression(RunFrame *f, Ast *expr, u8 *dst);
gb_internal void run_builtin(RunFrame *f, Ast *expr, BuiltinProcId id, u8 *dst);

gb_internal void run_call_expression(RunFrame *f, Ast *expr, u8 *dst) {
	ast_node(ce, CallExpr, expr);
	TypeAndValue proc_tv = type_and_value_of_expr(ce->proc);
	if (proc_tv.mode == Addressing_Type) {
		run_evaluate_to(f, ce->args[0], run_type_of(expr), dst);
		return;
	}
	Ast *proc_expr = unparen_expr(ce->proc);
	if (proc_expr->kind == Ast_BasicDirective) {
		if (proc_expr->BasicDirective.name.string == "run") {
			if (ce->run_code.count == 1) {
				run_evaluate(f, ce->run_code[0], dst);
			}
			return;
		}
		if (proc_tv.mode != Addressing_Builtin) {
			run_fail(expr, "#run cannot run #%.*s yet", LIT(proc_expr->BasicDirective.name.string));
			return;
		}
	}
	Entity *proc_entity = entity_of_node(proc_expr);
	if (proc_tv.mode == Addressing_Builtin) {
		BuiltinProcId id = proc_entity != nullptr ? cast(BuiltinProcId)proc_entity->Builtin.id : BuiltinProc_DIRECTIVE;
		run_builtin(f, expr, id, dst);
		return;
	}
	if (proc_entity != nullptr && (proc_entity->flags & EntityFlag_Disabled)) {
		return;
	}

	Entity *e = strip_entity_wrapping(proc_entity);
	u8 *callee = nullptr;
	Type *type = nullptr;
	if (e != nullptr && e->kind == Entity_Procedure) {
		callee = run_procedure_of_entity(e, expr);
		type = e->type;
	} else {
		run_evaluate(f, proc_expr, cast(u8 *)&callee);
		type = run_type_of(proc_expr);
	}
	Type *callee_type = proc_expr->tav.type;
	if (callee_type != nullptr && is_type_proc(callee_type) && callee_type != type &&
	    (base_type(callee_type)->Proc.is_poly_specialized || are_types_identical(callee_type, type))) {
		type = callee_type;
	}
	if (run_stopped(f)) {
		return;
	}
	if (callee == nullptr) {
		run_fail(expr, "#run called a nil procedure");
		return;
	}
	TypeProc *pt = &base_type(type)->Proc;
	isize param_count = pt->params != nullptr ? pt->params->Tuple.variables.count : 0;
	u8 **args = cast(u8 **)run_alloc(gb_max(param_count, cast(isize)1) * gb_size_of(u8 *), gb_size_of(u8 *));
	bool *given = cast(bool *)run_alloc(gb_max(param_count, cast(isize)1), 1);

	// NOTE: positional values, a tuple's spread over the parameters after it, as the backend does
	auto value_types = array_make<Type *>(run_stack_allocator());
	auto values = array_make<u8 *>(run_stack_allocator());
	for (Ast *arg : ce->split_args->positional) {
		isize at = gb_min(values.count, gb_max(param_count-1, cast(isize)0));
		Entity *pe = param_count > 0 ? pt->params->Tuple.variables[pt->variadic ? gb_min(at, cast(isize)pt->variadic_index) : at] : nullptr;
		if (pe != nullptr && (pe->kind == Entity_TypeName || pe->kind == Entity_Constant)) {
			array_add(&value_types, cast(Type *)nullptr);
			array_add(&values, cast(u8 *)nullptr);
			continue;
		}
		Type *at_type = run_type_of(arg);
		u8 *data = run_alloc(at_type);
		run_evaluate(f, arg, data);
		if (at_type != nullptr && is_type_tuple(at_type)) {
			for_array(i, at_type->Tuple.variables) {
				array_add(&value_types, at_type->Tuple.variables[i]->type);
				array_add(&values, data + type_offset_of(at_type, i, nullptr));
			}
		} else {
			array_add(&value_types, at_type);
			array_add(&values, data);
		}
	}
	if (run_stopped(f)) {
		return;
	}

	bool vari_expand = ce->ellipsis.pos.line != 0;
	auto c_vararg_types = array_make<Type *>(run_stack_allocator());
	auto c_varargs = array_make<u8 *>(run_stack_allocator());
	for (isize i = 0; i < param_count; i++) {
		Entity *pe = pt->params->Tuple.variables[i];
		if (pe->kind != Entity_Variable) {
			continue;
		}
		if (pt->variadic && i == pt->variadic_index) {
			if (pt->c_vararg) {
				for (isize j = i; j < values.count; j++) {
					array_add(&c_vararg_types, value_types[j]);
					array_add(&c_varargs, values[j]);
				}
				given[i] = true;
			} else if (vari_expand) {
				if (i < values.count) {
					args[i] = run_alloc(pe->type);
					run_convert(f, pe->type, args[i], value_types[i], values[i], expr);
					given[i] = true;
				}
			} else if (i < values.count) {
				args[i] = run_alloc(pe->type);
				run_variadic_slice(f, pe->type, value_types, values, i, args[i]);
				given[i] = true;
			}
			break;
		}
		if (i < values.count) {
			args[i] = run_alloc(pe->type);
			run_convert(f, pe->type, args[i], value_types[i], values[i], expr);
			given[i] = true;
		}
	}
	for (Ast *arg : ce->split_args->named) {
		ast_node(fv, FieldValue, arg);
		isize index = lookup_procedure_parameter(pt, fv->field->Ident.token.string);
		if (index < 0) {
			run_fail(arg, "#run cannot find the parameter %s", expr_to_string(fv->field));
			return;
		}
		Entity *pe = pt->params->Tuple.variables[index];
		if (pe->kind != Entity_Variable) {
			continue;
		}
		args[index] = run_alloc(pe->type);
		run_evaluate_to(f, fv->value, pe->type, args[index]);
		given[index] = true;
	}
	for (isize i = 0; i < param_count; i++) {
		Entity *pe = pt->params->Tuple.variables[i];
		if (pe->kind != Entity_Variable || given[i]) {
			continue;
		}
		args[i] = run_alloc(pe->type);
		if (!(pt->variadic && i == pt->variadic_index)) {
			run_default_argument(f, pe, pt, expr, args[i]);
		}
	}
	if (run_stopped(f)) {
		return;
	}
	Type *wanted = run_type_of(expr);
	if (dst == nullptr) {
		dst = run_alloc(wanted);
	}
	Type *results = base_type(type)->kind == Type_Proc ? base_type(type)->Proc.results : nullptr;
	if (results != nullptr && results->Tuple.variables.count > 1 && wanted != nullptr && base_type(wanted)->kind != Type_Tuple) {
		// NOTE: the first of several results, as `#optional_ok` and `#optional_allocator_error` give, from all of them
		u8 *all = run_alloc(results);
		run_call(f, callee, type, args, c_vararg_types, c_varargs, all, expr);
		gb_memmove(dst, all, run_size_of(wanted));
	} else {
		run_call(f, callee, type, args, c_vararg_types, c_varargs, dst, expr);
	}
	Entity *callee_entity = nullptr;
	if (DeclInfo **decl = map_get(&run_shared.procedures, callee)) {
		callee_entity = (*decl)->entity.load();
	} else {
		Entity *e = strip_entity_wrapping(entity_of_node(proc_expr));
		if (e != nullptr && e->kind == Entity_Procedure && e->Procedure.is_foreign) {
			callee_entity = e;
		}
	}
	if (callee_entity != nullptr && entity_has_deferred_procedure(callee_entity) && !run_stopped(f)) {
		run_defer_procedure(f, callee_entity, pt, args, run_type_of(expr), dst, expr);
	}
}


gb_internal u64 run_count_bits(u64 v, i64 bits, BuiltinProcId id) {
	if (bits < 64) {
		v &= (1ull << bits) - 1;
	}
	switch (id) {
	case BuiltinProc_count_ones:  return __popcnt64(v);
	case BuiltinProc_count_zeros: return bits - __popcnt64(v);
	case BuiltinProc_count_trailing_zeros: {
		if (v == 0) return bits;
		unsigned long index = 0;
		_BitScanForward64(&index, v);
		return index;
	}
	case BuiltinProc_count_leading_zeros: {
		if (v == 0) return bits;
		unsigned long index = 0;
		_BitScanReverse64(&index, v);
		return bits - 1 - index;
	}
	}
	return 0;
}

gb_internal bool run_atomic_location(u8 *p, isize size, Ast *at) {
	if (p == nullptr) {
		run_fail(at, "#run dereferenced nil");
		return false;
	}
	if (!gb_is_power_of_two(size) || size > 16 || (cast(uintptr)p & (size-1)) != 0 ||
	    (size == 16 && !IsProcessorFeaturePresent(PF_COMPARE_EXCHANGE128))) {
		run_fail(at, "#run requires a naturally aligned, host lock-free atomic value");
		return false;
	}
	return true;
}

// x64's locked compare-exchange is a full barrier for every success and failure ordering.
// On failure, expected receives the observed value.
gb_internal bool run_atomic_compare_exchange(u8 *p, isize size, u8 *expected, u8 const *desired) {
#if defined(GB_SYSTEM_WINDOWS)
	u64 before = 0, after = 0, observed = 0;
	memcpy(&before, expected, gb_min(size, 8));
	memcpy(&after, desired, gb_min(size, 8));
	switch (size) {
	case 1: observed = cast(u8)_InterlockedCompareExchange8(cast(volatile char *)p, cast(char)after, cast(char)before); break;
	case 2: observed = cast(u16)_InterlockedCompareExchange16(cast(volatile short *)p, cast(short)after, cast(short)before); break;
	case 4: observed = cast(u32)_InterlockedCompareExchange(cast(volatile long *)p, cast(long)after, cast(long)before); break;
	case 8: observed = cast(u64)_InterlockedCompareExchange64(cast(volatile i64 *)p, cast(i64)after, cast(i64)before); break;
	case 16: {
		i64 high;
		memcpy(&high, desired+8, 8);
		return _InterlockedCompareExchange128(cast(volatile i64 *)p, high, cast(i64)after, cast(i64 *)expected) != 0;
	}
	default: GB_ASSERT(false); break;
	}
	memcpy(expected, &observed, size);
	return observed == before;
#else
	switch (size) {
	case 1: return __atomic_compare_exchange_n(cast(u8 *)p, cast(u8 *)expected, *cast(u8 const *)desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	case 2: return __atomic_compare_exchange_n(cast(u16 *)p, cast(u16 *)expected, *cast(u16 const *)desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	case 4: return __atomic_compare_exchange_n(cast(u32 *)p, cast(u32 *)expected, *cast(u32 const *)desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	case 8: return __atomic_compare_exchange_n(cast(u64 *)p, cast(u64 *)expected, *cast(u64 const *)desired, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	case 16: {
		u64 exp_lo, exp_hi, des_lo, des_hi;
		memcpy(&exp_lo, expected, 8);
		memcpy(&exp_hi, expected + 8, 8);
		memcpy(&des_lo, desired, 8);
		memcpy(&des_hi, desired + 8, 8);
		bool ok;
		__asm__ volatile(
			"lock cmpxchg16b %1\n\t"
			"sete %0"
			: "=q"(ok), "+m"(*cast(volatile u64 (*)[2])p), "+a"(exp_lo), "+d"(exp_hi)
			: "b"(des_lo), "c"(des_hi)
			: "memory", "cc"
		);
		if (!ok) {
			memcpy(expected, &exp_lo, 8);
			memcpy(expected + 8, &exp_hi, 8);
		}
		return ok;
	}
	default: GB_ASSERT(false); return false;
	}
#endif
}

gb_internal std::memory_order run_atomic_order(Ast *arg) {
	switch (cast(OdinAtomicMemoryOrder)exact_value_to_i64(arg->tav.value())) {
	case OdinAtomicMemoryOrder_relaxed: return std::memory_order_relaxed;
	case OdinAtomicMemoryOrder_consume:
	case OdinAtomicMemoryOrder_acquire: return std::memory_order_acquire;
	case OdinAtomicMemoryOrder_release: return std::memory_order_release;
	case OdinAtomicMemoryOrder_acq_rel: return std::memory_order_acq_rel;
	case OdinAtomicMemoryOrder_seq_cst: return std::memory_order_seq_cst;
	default: GB_PANIC("invalid atomic memory order"); return std::memory_order_seq_cst;
	}
}

gb_internal void run_atomic_read(u8 *p, isize size, u8 *dst, std::memory_order order) {
	if (size == 16) {
		alignas(16) u8 zero[16] = {};
		alignas(16) u8 observed[16] = {};
		run_atomic_compare_exchange(p, size, observed, zero);
		memcpy(dst, observed, size);
		return;
	}

	// A naturally aligned x64 load through eight bytes is atomic. Seq_Cst pairs with locked stores.
	u64 bits = 0;
#if defined(GB_SYSTEM_WINDOWS)
	switch (size) {
	case 1: bits = cast(u8)__iso_volatile_load8(cast(volatile char *)p); break;
	case 2: bits = cast(u16)__iso_volatile_load16(cast(volatile short *)p); break;
	case 4: bits = cast(u32)__iso_volatile_load32(cast(volatile int *)p); break;
	case 8: bits = cast(u64)__iso_volatile_load64(cast(volatile i64 *)p); break;
	}
	if (order != std::memory_order_relaxed) std::atomic_signal_fence(std::memory_order_acquire);
#else
	int memorder = order == std::memory_order_relaxed ? __ATOMIC_RELAXED :
	               order == std::memory_order_seq_cst ? __ATOMIC_SEQ_CST : __ATOMIC_ACQUIRE;
	switch (size) {
	case 1: bits = __atomic_load_n(cast(u8 *)p, memorder); break;
	case 2: bits = __atomic_load_n(cast(u16 *)p, memorder); break;
	case 4: bits = __atomic_load_n(cast(u32 *)p, memorder); break;
	case 8: bits = __atomic_load_n(cast(u64 *)p, memorder); break;
	}
#endif
	memcpy(dst, &bits, size);
}

gb_internal void run_atomic_write(u8 *p, isize size, u8 const *src, std::memory_order order) {
	if (size == 16) {
		alignas(16) u8 observed[16] = {};
		while (!run_atomic_compare_exchange(p, size, observed, src)) {}
		return;
	}

	u64 bits = 0;
	memcpy(&bits, src, size);
#if defined(GB_SYSTEM_WINDOWS)
	if (order == std::memory_order_seq_cst) {
		switch (size) {
		case 1: _InterlockedExchange8(cast(volatile char *)p, cast(char)bits); break;
		case 2: _InterlockedExchange16(cast(volatile short *)p, cast(short)bits); break;
		case 4: _InterlockedExchange(cast(volatile long *)p, cast(long)bits); break;
		case 8: _InterlockedExchange64(cast(volatile i64 *)p, cast(i64)bits); break;
		}
		return;
	}
	if (order == std::memory_order_release) std::atomic_signal_fence(std::memory_order_release);
	switch (size) {
	case 1: __iso_volatile_store8(cast(volatile char *)p, cast(char)bits); break;
	case 2: __iso_volatile_store16(cast(volatile short *)p, cast(short)bits); break;
	case 4: __iso_volatile_store32(cast(volatile int *)p, cast(int)bits); break;
	case 8: __iso_volatile_store64(cast(volatile i64 *)p, cast(i64)bits); break;
	}
#else
	int memorder = order == std::memory_order_relaxed ? __ATOMIC_RELAXED :
	               order == std::memory_order_seq_cst ? __ATOMIC_SEQ_CST : __ATOMIC_RELEASE;
	switch (size) {
	case 1: __atomic_store_n(cast(u8 *)p, cast(u8)bits, memorder); break;
	case 2: __atomic_store_n(cast(u16 *)p, cast(u16)bits, memorder); break;
	case 4: __atomic_store_n(cast(u32 *)p, cast(u32)bits, memorder); break;
	case 8: __atomic_store_n(cast(u64 *)p, cast(u64)bits, memorder); break;
	}
#endif
}

gb_internal void run_builtin(RunFrame *f, Ast *expr, BuiltinProcId id, u8 *dst) {
	ast_node(ce, CallExpr, expr);
	Type *t = run_type_of(expr);
	auto arg = [&](isize i) -> Ast * { return ce->args[i]; };
	switch (id) {
	case BuiltinProc_len:
	case BuiltinProc_cap: {
		Type *at = run_type_of(arg(0));
		u8 *p = run_address(f, arg(0));
		if (run_stopped(f)) return;
		if (is_type_pointer(at)) {
			p = *cast(u8 **)p;
			at = type_deref(at);
		}
		Type *bt = base_type(at);
		isize n = 0;
		if (run_is_soa(bt)) {
			n = cast(isize)run_soa_count(bt, p);
			if (id == BuiltinProc_cap && bt->Struct.soa_kind == StructSoa_Dynamic) {
				type_set_offsets(bt);
				n = *cast(isize *)(p + bt->Struct.offsets[run_soa_column_count(bt) + 1]);
			}
		} else if (id == BuiltinProc_cap && bt->kind == Type_DynamicArray) {
			n = *cast(isize *)(p + 2*build_context.int_size);
		} else if (bt->kind == Type_Map) {
			u64 data = *cast(u64 *)p;
			n = id == BuiltinProc_cap ? (data != 0 ? cast(isize)(1ull << (data & 63)) : 0) : *cast(isize *)(p + build_context.int_size);
		} else if (id == BuiltinProc_cap && bt->kind == Type_FixedCapacityDynamicArray) {
			n = cast(isize)bt->FixedCapacityDynamicArray.capacity;
		} else {
			u8 *data = nullptr;
			Type *elem = nullptr;
			n = run_sequence(at, p, &data, &elem);
			if (n < 0) {
				run_fail(expr, "#run cannot take the length of %s yet", type_to_string(at));
				return;
			}
		}
		run_store(t, dst, cast(u64)n);
		return;
	}
	case BuiltinProc_type_info_of: {
		Ast *a = arg(0);
		Type *of = nullptr;
		if (a->tav.mode == Addressing_Type) {
			of = a->tav.type;
		} else {
			u64 id = 0;
			run_evaluate(f, a, cast(u8 *)&id);
			of = run_type_of_typeid(id);
		}
		*cast(u8 **)dst = of != nullptr ? run_type_info(of) : nullptr;
		return;
	}
	case BuiltinProc_typeid_of:
		*cast(u64 *)dst = run_typeid(arg(0)->tav.type);
		return;
	case BuiltinProc_min:
	case BuiltinProc_max: {
		u8 *best = run_alloc(t);
		run_evaluate_to(f, arg(0), t, best);
		u8 *x = run_alloc(t);
		for (isize i = 1; i < ce->args.count; i++) {
			run_evaluate_to(f, arg(i), t, x);
			if (run_stopped(f)) return;
			if (run_compare(id == BuiltinProc_min ? Token_Lt : Token_Gt, t, x, best, expr)) {
				gb_memmove(best, x, run_size_of(t));
			}
		}
		gb_memmove(dst, best, run_size_of(t));
		return;
	}
	case BuiltinProc_abs: {
		u8 *x = run_alloc(t);
		run_evaluate_to(f, arg(0), t, x);
		if (run_stopped(f)) return;
		if (run_is_integer_128(t)) {
			u64 low = 0, high = 0;
			run_load_128(t, x, &low, &high);
			if (run_is_signed(t) && (high >> 63) != 0) {
				low = ~low + 1;
				high = ~high + (low == 0);
			}
			run_store_128(t, dst, low, high);
			return;
		}
		if (!run_check_scalar(core_type(t), expr)) return;
		if (is_type_float(core_type(t))) {
			f64 v = run_load_float(t, x);
			run_store_float(t, dst, v < 0 ? -v : v);
		} else {
			u64 v = run_load(t, x);
			run_store(t, dst, run_is_signed(t) && cast(i64)v < 0 ? cast(u64)0 - v : v);
		}
		return;
	}
	case BuiltinProc_clamp: {
		u8 *x = run_alloc(t);
		u8 *lo = run_alloc(t);
		u8 *hi = run_alloc(t);
		run_evaluate_to(f, arg(0), t, x);
		run_evaluate_to(f, arg(1), t, lo);
		run_evaluate_to(f, arg(2), t, hi);
		if (run_stopped(f)) return;
		u8 *r = run_compare(Token_Lt, t, x, lo, expr) ? lo : run_compare(Token_Gt, t, x, hi, expr) ? hi : x;
		gb_memmove(dst, r, run_size_of(t));
		return;
	}
	case BuiltinProc_constant_utf16_cstring: {
		TypeAndValue tav = type_and_value_of_expr(arg(0));
		GB_ASSERT(tav.value.kind == ExactValue_String);
		isize count = 0;
		*cast(u16 **)dst = run_constant_utf16(tav.value.value_string, &count);
		return;
	}
	case BuiltinProc_raw_data: {
		Type *at = run_type_of(arg(0));
		u8 *p = run_address(f, arg(0));
		if (run_stopped(f)) return;
		if (is_type_pointer(at) || is_type_multi_pointer(at) || is_type_cstring(at) || is_type_cstring16(at)) {
			*cast(u8 **)dst = *cast(u8 **)p;
		} else {
			u8 *data = nullptr;
			Type *elem = nullptr;
			run_sequence(at, p, &data, &elem);
			*cast(u8 **)dst = data;
		}
		return;
	}
	case BuiltinProc_expand_values: {
		Type *at = base_type(run_type_of(arg(0)));
		u8 *p = run_address(f, arg(0));
		if (run_stopped(f)) return;
		if (at->kind == Type_Struct) {
			type_set_offsets(at);
			for_array(i, at->Struct.fields) {
				gb_memmove(dst + type_offset_of(t, i, nullptr), p + at->Struct.offsets[i], run_size_of(at->Struct.fields[i]->type));
			}
		} else {
			i64 size = run_size_of(at->Array.elem);
			for (i64 i = 0; i < at->Array.count; i++) {
				gb_memmove(dst + type_offset_of(t, i, nullptr), p + i*size, size);
			}
		}
		return;
	}
	case BuiltinProc_mem_copy:
	case BuiltinProc_mem_copy_non_overlapping: {
		u8 *to = nullptr;
		u8 *from = nullptr;
		run_evaluate_to(f, arg(0), t_rawptr, cast(u8 *)&to);
		run_evaluate_to(f, arg(1), t_rawptr, cast(u8 *)&from);
		i64 n = run_evaluate_integer(f, arg(2));
		if (run_stopped(f)) return;
		if (n > 0) gb_memmove(to, from, n);
		return;
	}
	case BuiltinProc_mem_zero:
	case BuiltinProc_mem_zero_volatile: {
		u8 *to = nullptr;
		run_evaluate_to(f, arg(0), t_rawptr, cast(u8 *)&to);
		i64 n = run_evaluate_integer(f, arg(1));
		if (run_stopped(f)) return;
		if (n > 0) gb_zero_size(to, n);
		return;
	}
	case BuiltinProc_ptr_offset: {
		u8 *p = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&p);
		i64 n = run_evaluate_integer(f, arg(1));
		*cast(u8 **)dst = p + n * run_size_of(type_deref(run_type_of(arg(0)), true));
		return;
	}
	case BuiltinProc_ptr_sub: {
		u8 *a = nullptr;
		u8 *b = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&a);
		run_evaluate(f, arg(1), cast(u8 *)&b);
		i64 size = gb_max(run_size_of(type_deref(run_type_of(arg(0)), true)), cast(i64)1);
		run_store(t, dst, cast(u64)((a - b) / size));
		return;
	}
	case BuiltinProc_count_ones:
	case BuiltinProc_count_zeros:
	case BuiltinProc_count_trailing_zeros:
	case BuiltinProc_count_leading_zeros:
	case BuiltinProc_byte_swap: {
		u8 *x = run_alloc(t);
		run_evaluate_to(f, arg(0), t, x);
		if (run_stopped(f) || !run_check_scalar(t, expr)) return;
		u64 v = run_load(t, x);
		i64 bits = run_size_of(t)*8;
		run_store(t, dst, id == BuiltinProc_byte_swap ? run_byte_swap(v, run_size_of(t)) : run_count_bits(v, bits, id));
		return;
	}
	case BuiltinProc_overflow_add:
	case BuiltinProc_overflow_sub:
	case BuiltinProc_overflow_mul: {
		Type *vt = t->Tuple.variables[0]->type;
		u8 *a = run_alloc(vt);
		u8 *b = run_alloc(vt);
		run_evaluate_to(f, arg(0), vt, a);
		run_evaluate_to(f, arg(1), vt, b);
		if (run_stopped(f) || !run_check_scalar(vt, expr)) return;
		u64 x = run_load(vt, a);
		u64 y = run_load(vt, b);
		i64 bits = run_size_of(vt)*8;
		u64 r = id == BuiltinProc_overflow_add ? x + y : id == BuiltinProc_overflow_sub ? x - y : x * y;
		u8 *rp = dst + type_offset_of(t, 0, nullptr);
		run_store(vt, rp, r);
		u64 back = run_load(vt, rp);
		bool overflow = false;
		if (run_is_signed(vt)) {
			i64 sx = cast(i64)x, sy = cast(i64)y;
			if (id == BuiltinProc_overflow_mul) {
				i64 hi = 0;
				i64 lo = _mul128(sx, sy, &hi);
				overflow = bits == 64 ? (hi != (lo >> 63)) : cast(i64)back != lo || hi != (lo >> 63);
			} else {
				i64 exact = id == BuiltinProc_overflow_add ? sx + sy : sx - sy;
				overflow = bits == 64 ? (id == BuiltinProc_overflow_add ? ((sx ^ exact) & (sy ^ exact)) < 0 : ((sx ^ sy) & (sx ^ exact)) < 0)
				                      : cast(i64)back != exact;
			}
		} else {
			u64 mask = bits == 64 ? ~0ull : (1ull << bits) - 1;
			if (id == BuiltinProc_overflow_mul) {
				u64 hi = 0;
				u64 lo = _umul128(x & mask, y & mask, &hi);
				overflow = hi != 0 || (lo & ~mask) != 0;
			} else if (id == BuiltinProc_overflow_add) {
				overflow = ((x & mask) + (y & mask)) > mask || (bits == 64 && r < x);
			} else {
				overflow = (y & mask) > (x & mask);
			}
		}
		run_store(t->Tuple.variables[1]->type, dst + type_offset_of(t, 1, nullptr), overflow);
		return;
	}
	case BuiltinProc_sqrt: {
		u8 *x = run_alloc(t);
		run_evaluate_to(f, arg(0), t, x);
		if (run_stopped(f) || !run_check_scalar(t, expr)) return;
		f64 v = run_load_float(t, x);
		run_store_float(t, dst, run_size_of(t) == 4 ? cast(f64)sqrtf(cast(f32)v) : sqrt(v));
		return;
	}
	case BuiltinProc_unaligned_load:
	case BuiltinProc_volatile_load:
	case BuiltinProc_non_temporal_load:
	case BuiltinProc_atomic_load:
	case BuiltinProc_atomic_load_explicit: {
		u8 *p = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&p);
		if (run_stopped(f)) return;
		if (p == nullptr) {
			run_fail(expr, "#run dereferenced nil");
			return;
		}
		isize size = run_size_of(t);
		if (id == BuiltinProc_atomic_load || id == BuiltinProc_atomic_load_explicit) {
			if (!run_atomic_location(p, size, expr)) return;
			std::memory_order order = id == BuiltinProc_atomic_load_explicit ? run_atomic_order(arg(1)) : std::memory_order_seq_cst;
			run_atomic_read(p, size, dst, order);
		} else {
			gb_memmove(dst, p, size);
		}
		return;
	}
	case BuiltinProc_unaligned_store:
	case BuiltinProc_volatile_store:
	case BuiltinProc_non_temporal_store:
	case BuiltinProc_atomic_store:
	case BuiltinProc_atomic_store_explicit: {
		u8 *p = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&p);
		Type *vt = type_deref(run_type_of(arg(0)));
		u8 *v = run_alloc(vt);
		run_evaluate_to(f, arg(1), vt, v);
		if (run_stopped(f)) return;
		if (p == nullptr) {
			run_fail(expr, "#run dereferenced nil");
			return;
		}
		isize size = run_size_of(vt);
		if (id == BuiltinProc_atomic_store || id == BuiltinProc_atomic_store_explicit) {
			if (!run_atomic_location(p, size, expr)) return;
			std::memory_order order = id == BuiltinProc_atomic_store_explicit ? run_atomic_order(arg(2)) : std::memory_order_seq_cst;
			run_atomic_write(p, size, v, order);
		} else {
			gb_memmove(p, v, size);
		}
		return;
	}
	case BuiltinProc_atomic_add:
	case BuiltinProc_atomic_add_explicit:
	case BuiltinProc_atomic_sub:
	case BuiltinProc_atomic_sub_explicit:
	case BuiltinProc_atomic_and:
	case BuiltinProc_atomic_and_explicit:
	case BuiltinProc_atomic_nand:
	case BuiltinProc_atomic_nand_explicit:
	case BuiltinProc_atomic_or:
	case BuiltinProc_atomic_or_explicit:
	case BuiltinProc_atomic_xor:
	case BuiltinProc_atomic_xor_explicit:
	case BuiltinProc_atomic_exchange:
	case BuiltinProc_atomic_exchange_explicit: {
		u8 *p = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&p);
		Type *vt = type_deref(run_type_of(arg(0)));
		u8 *v = run_alloc(vt);
		run_evaluate_to(f, arg(1), vt, v);
		if (run_stopped(f)) return;
		isize size = run_size_of(vt);
		if (!run_atomic_location(p, size, expr)) return;
		u64 operand[2] = {};
		memcpy(operand, v, size);
		alignas(16) u64 old[2] = {};
		u64 next[2];
		run_atomic_read(p, size, cast(u8 *)old, std::memory_order_relaxed);
		do {
			switch (id) {
			case BuiltinProc_atomic_add: case BuiltinProc_atomic_add_explicit:
				next[0] = old[0] + operand[0];
				next[1] = old[1] + operand[1] + (next[0] < old[0]);
				break;
			case BuiltinProc_atomic_sub: case BuiltinProc_atomic_sub_explicit:
				next[0] = old[0] - operand[0];
				next[1] = old[1] - operand[1] - (old[0] < operand[0]);
				break;
			case BuiltinProc_atomic_and: case BuiltinProc_atomic_and_explicit:
				next[0] = old[0] & operand[0]; next[1] = old[1] & operand[1]; break;
			case BuiltinProc_atomic_nand: case BuiltinProc_atomic_nand_explicit:
				next[0] = ~(old[0] & operand[0]); next[1] = ~(old[1] & operand[1]); break;
			case BuiltinProc_atomic_or: case BuiltinProc_atomic_or_explicit:
				next[0] = old[0] | operand[0]; next[1] = old[1] | operand[1]; break;
			case BuiltinProc_atomic_xor: case BuiltinProc_atomic_xor_explicit:
				next[0] = old[0] ^ operand[0]; next[1] = old[1] ^ operand[1]; break;
			case BuiltinProc_atomic_exchange: case BuiltinProc_atomic_exchange_explicit:
				next[0] = operand[0]; next[1] = operand[1]; break;
			default: GB_ASSERT(false); return;
			}
		} while (!run_atomic_compare_exchange(p, size, cast(u8 *)old, cast(u8 const *)next));
		memcpy(dst, old, size);
		return;
	}
	case BuiltinProc_atomic_compare_exchange_strong:
	case BuiltinProc_atomic_compare_exchange_strong_explicit:
	case BuiltinProc_atomic_compare_exchange_weak:
	case BuiltinProc_atomic_compare_exchange_weak_explicit: {
		u8 *p = nullptr;
		run_evaluate(f, arg(0), cast(u8 *)&p);
		Type *vt = type_deref(run_type_of(arg(0)));
		alignas(16) u8 expected[16] = {};
		u8 *desired = run_alloc(vt);
		run_evaluate_to(f, arg(1), vt, expected);
		run_evaluate_to(f, arg(2), vt, desired);
		if (run_stopped(f)) return;
		isize size = run_size_of(vt);
		if (!run_atomic_location(p, size, expr)) return;
		bool equal = run_atomic_compare_exchange(p, size, expected, desired);
		if (is_type_tuple(t)) {
			gb_memmove(dst + type_offset_of(t, 0, nullptr), expected, size);
			run_store(t->Tuple.variables[1]->type, dst + type_offset_of(t, 1, nullptr), equal);
		} else {
			gb_memmove(dst, expected, size);
		}
		return;
	}
	case BuiltinProc_expect:
		run_evaluate_to(f, arg(0), t, dst);
		return;
	case BuiltinProc_type_map_info: {
		u8 *info = run_map_info(arg(0)->tav.type, expr);
		if (info != nullptr) {
			*cast(u8 **)dst = info;
		}
		return;
	}
	case BuiltinProc_type_map_cell_info:
		*cast(u8 **)dst = run_map_cell_info(arg(0)->tav.type);
		return;
	case BuiltinProc_simd_lanes_eq:
	case BuiltinProc_simd_lanes_ne:
	case BuiltinProc_simd_lanes_lt:
	case BuiltinProc_simd_lanes_le:
	case BuiltinProc_simd_lanes_gt:
	case BuiltinProc_simd_lanes_ge: {
		Type *vt = run_type_of(arg(0));
		Type *elem = base_type(vt)->SimdVector.elem;
		Type *result_elem = base_type(t)->SimdVector.elem;
		u8 *a = run_alloc(vt);
		u8 *b = run_alloc(vt);
		run_evaluate_to(f, arg(0), vt, a);
		run_evaluate_to(f, arg(1), vt, b);
		if (run_stopped(f)) return;
		TokenKind op = Token_CmpEq;
		switch (id) {
		case BuiltinProc_simd_lanes_ne: op = Token_NotEq; break;
		case BuiltinProc_simd_lanes_lt: op = Token_Lt;    break;
		case BuiltinProc_simd_lanes_le: op = Token_LtEq;  break;
		case BuiltinProc_simd_lanes_gt: op = Token_Gt;    break;
		case BuiltinProc_simd_lanes_ge: op = Token_GtEq;  break;
		}
		isize elem_size = run_size_of(elem);
		isize result_size = run_size_of(result_elem);
		for (i64 i = 0; i < base_type(vt)->SimdVector.count; i++) {
			bool lane = run_compare(op, elem, a + i*elem_size, b + i*elem_size, expr);
			run_store(result_elem, dst + i*result_size, lane ? ~cast(u64)0 : 0);
		}
		return;
	}
	case BuiltinProc_simd_reduce_min:
	case BuiltinProc_simd_reduce_max:
	case BuiltinProc_simd_reduce_and:
	case BuiltinProc_simd_reduce_or:
	case BuiltinProc_simd_reduce_xor:
	case BuiltinProc_simd_reduce_any:
	case BuiltinProc_simd_reduce_all: {
		Type *vt = run_type_of(arg(0));
		Type *elem = base_type(vt)->SimdVector.elem;
		i64 count = base_type(vt)->SimdVector.count;
		u8 *v = run_alloc(vt);
		run_evaluate_to(f, arg(0), vt, v);
		if (run_stopped(f)) return;
		isize elem_size = run_size_of(elem);
		if (id == BuiltinProc_simd_reduce_min || id == BuiltinProc_simd_reduce_max) {
			u8 *best = v;
			for (i64 i = 1; i < count; i++) {
				if (run_compare(id == BuiltinProc_simd_reduce_min ? Token_Lt : Token_Gt, elem, v + i*elem_size, best, expr)) {
					best = v + i*elem_size;
				}
			}
			gb_memmove(dst, best, elem_size);
			return;
		}
		u64 result = run_load(elem, v);
		for (i64 i = 1; i < count; i++) {
			u64 lane = run_load(elem, v + i*elem_size);
			switch (id) {
			case BuiltinProc_simd_reduce_and: result &= lane; break;
			case BuiltinProc_simd_reduce_or:  result |= lane; break;
			case BuiltinProc_simd_reduce_xor: result ^= lane; break;
			case BuiltinProc_simd_reduce_any: result = result != 0 || lane != 0; break;
			case BuiltinProc_simd_reduce_all: result = result != 0 && lane != 0; break;
			}
		}
		run_store(t, dst, result);
		return;
	}
	case BuiltinProc_simd_select: {
		Type *ct = run_type_of(arg(0));
		Type *cond_elem = base_type(ct)->SimdVector.elem;
		Type *elem = base_type(t)->SimdVector.elem;
		u8 *c = run_alloc(ct);
		u8 *x = run_alloc(t);
		u8 *y = run_alloc(t);
		run_evaluate_to(f, arg(0), ct, c);
		run_evaluate_to(f, arg(1), t, x);
		run_evaluate_to(f, arg(2), t, y);
		if (run_stopped(f)) return;
		isize cond_size = run_size_of(cond_elem);
		isize elem_size = run_size_of(elem);
		for (i64 i = 0; i < base_type(t)->SimdVector.count; i++) {
			bool pick = run_load(cond_elem, c + i*cond_size) != 0;
			gb_memmove(dst + i*elem_size, (pick ? x : y) + i*elem_size, elem_size);
		}
		return;
	}
	case BuiltinProc_atomic_thread_fence:
		std::atomic_thread_fence(run_atomic_order(arg(0)));
		return;
	case BuiltinProc_atomic_signal_fence:
		std::atomic_signal_fence(run_atomic_order(arg(0)));
		return;
	case BuiltinProc_cpu_relax:
	case BuiltinProc_prefetch_read_instruction:
	case BuiltinProc_prefetch_read_data:
	case BuiltinProc_prefetch_write_instruction:
	case BuiltinProc_prefetch_write_data:
		return;
	case BuiltinProc_trap:
	case BuiltinProc_debug_trap:
		run_fail(expr, "#run reached a trap");
		return;
	case BuiltinProc_unreachable:
		run_fail(expr, "#run reached unreachable()");
		return;
#if defined(GB_SYSTEM_LINUX) && defined(GB_ARCH_64_BIT)
	case BuiltinProc_syscall: {
		u64 a[7] = {};
		isize n = gb_min(ce->args.count, cast(isize)7);
		for (isize i = 0; i < n; i++) {
			Type *at = run_type_of(arg(i));
			u8 buf[8] = {};
			run_evaluate_to(f, arg(i), at, buf);
			if (run_stopped(f)) return;
			a[i] = run_load(at, buf);
		}
		register u64 rax __asm__("rax") = a[0];
		register u64 rdi __asm__("rdi") = a[1];
		register u64 rsi __asm__("rsi") = a[2];
		register u64 rdx __asm__("rdx") = a[3];
		register u64 r10 __asm__("r10") = a[4];
		register u64 r8  __asm__("r8")  = a[5];
		register u64 r9  __asm__("r9")  = a[6];
		__asm__ volatile(
			"syscall"
			: "+r"(rax)
			: "r"(rdi), "r"(rsi), "r"(rdx), "r"(r10), "r"(r8), "r"(r9)
			: "rcx", "r11", "memory"
		);
		if (dst != nullptr && t != nullptr) {
			run_store(t, dst, rax);
		}
		return;
	}
#endif
	case BuiltinProc_valgrind_client_request: {
		if (ce->args.count > 0 && dst != nullptr && t != nullptr) {
			run_evaluate_to(f, arg(0), t, dst);
		}
		return;
	}
	case BuiltinProc_DIRECTIVE: {
		Ast *proc = unparen_expr(ce->proc);
		String name = proc->BasicDirective.name.string;
		if (name == "location") {
			String procedure = f->entity != nullptr ? f->entity->token.string : String{};
			TokenPos pos = ast_token(expr).pos;
			if (ce->args.count > 0) {
				Entity *e = entity_of_node(ce->args[0]);
				if (e != nullptr) {
					procedure = e->token.string;
					pos = e->token.pos;
				}
			}
			run_write_location(dst, procedure, pos);
			return;
		}
		if (name == "assert" || name == "panic") {
			return;
		}
		run_fail(expr, "#run cannot run #%.*s yet", LIT(name));
		return;
	}
	}
	run_fail(expr, "#run cannot run the built-in procedure '%.*s' yet", LIT(builtin_procs[id].name));
}


gb_internal void run_type_assertion(RunFrame *f, Ast *expr, u8 *dst) {
	ast_node(ta, TypeAssertion, expr);
	Type *t = run_type_of(expr);
	bool with_ok = is_type_tuple(t);
	Type *target = with_ok ? t->Tuple.variables[0]->type : t;
	Type *from = run_type_of(ta->expr);
	u8 *p = run_address(f, ta->expr);
	if (run_stopped(f)) {
		return;
	}
	bool ok = false;
	u8 *data = p;
	if (is_type_any(from)) {
		data = *cast(u8 **)p;
		ok = *cast(u64 *)(p + 8) == run_typeid(target) && data != nullptr;
	} else {
		Type *variant = run_union_variant(from, p);
		if (variant != nullptr) {
			if (are_types_identical(variant, target)) {
				ok = true;
			} else {
				Type *vt = type_info_variant_shim_type(base_type(from), target);
				if (vt != nullptr && are_types_identical(variant, vt)) {
					data = *cast(u8 **)p;
					ok = data != nullptr;
				}
			}
		}
	}
	if (!ok && !with_ok) {
		run_fail(expr, "#run failed the type assertion %s", expr_to_string(expr));
		return;
	}
	if (ok) {
		gb_memmove(dst, data, run_size_of(target));
	}
	if (with_ok) {
		run_store(t->Tuple.variables[1]->type, dst + type_offset_of(t, 1, nullptr), ok);
	}
}

// The value of an `or_else`, `or_return` or `or_branch` operand: all but the last of its tuple, and whether it holds one
gb_internal bool run_optional(RunFrame *f, Ast *x, u8 *dst, Type **last_type, u8 **last) {
	Type *t = run_type_of(x);
	u8 *p = run_alloc(t);
	run_evaluate(f, x, p);
	if (run_stopped(f)) {
		return false;
	}
	if (!is_type_tuple(t)) {
		*last_type = t;
		*last = p;
		return is_type_boolean(t) ? run_load(t, p) != 0 : run_is_nil(t, p);
	}
	isize count = t->Tuple.variables.count;
	Type *lt = t->Tuple.variables[count-1]->type;
	u8 *lp = p + type_offset_of(t, count-1, nullptr);
	*last_type = lt;
	*last = lp;
	if (dst != nullptr) {
		if (count == 2) {
			gb_memmove(dst, p + type_offset_of(t, 0, nullptr), run_size_of(t->Tuple.variables[0]->type));
		} else if (count > 2) {
			// NOTE: the values but the last, as a tuple, lay out as they do in the whole one
			for (isize i = 0; i < count-1; i++) {
				i64 offset = type_offset_of(t, i, nullptr);
				gb_memmove(dst + offset, p + offset, run_size_of(t->Tuple.variables[i]->type));
			}
		}
	}
	return is_type_boolean(lt) ? run_load(lt, lp) != 0 : run_is_nil(lt, lp);
}

gb_internal void run_evaluate_node(RunFrame *f, Ast *expr, u8 *dst);

gb_internal void run_evaluate(RunFrame *f, Ast *expr, u8 *dst) {
	if (expr->state_flags == 0) {
		run_evaluate_node(f, expr, dst);
		return;
	}
	u16 prev = f->state_flags;
	f->state_flags = run_state_flags(prev, expr->state_flags);
	run_evaluate_node(f, expr, dst);
	f->state_flags = prev;
}

gb_internal void run_evaluate_node(RunFrame *f, Ast *expr, u8 *dst) {
	if (run_stopped(f)) {
		return;
	}
	run_current_lane.node = expr;
	TypeAndValue tav = type_and_value_of_expr(expr);
	// NOTE: anything with a value is that value, as the backend has it, such as a type compared with a typeid
	if (tav.value.kind != ExactValue_Invalid) {
		run_cached_constant(f, expr, run_type_of(expr), dst);
		return;
	}
	if (tav.mode == Addressing_Type) {
		*cast(u64 *)dst = run_typeid(tav.type);
		return;
	}
	switch (expr->kind) {
	case Ast_ParenExpr:
		run_evaluate(f, expr->ParenExpr.expr, dst);
		return;
	case Ast_Ident:
	case Ast_SelectorExpr: {
		Entity *e = strip_entity_wrapping(entity_of_node(expr));
		if (e != nullptr && e->kind == Entity_Procedure) {
			*cast(u8 **)dst = run_procedure_of_entity(e, expr);
			return;
		}
		if (e != nullptr && e->kind == Entity_Nil) {
			return;
		}
		if (expr->kind == Ast_SelectorExpr && expr->SelectorExpr.swizzle_count > 0) {
			ast_node(se, SelectorExpr, expr);
			Type *at = base_type(run_type_of(se->expr));
			u8 *p = run_address(f, se->expr);
			Type *elem = at->kind == Type_Array ? at->Array.elem : nullptr;
			if (elem == nullptr) {
				run_fail(expr, "#run cannot run swizzles of %s yet", type_to_string(at));
				return;
			}
			i64 size = run_size_of(elem);
			for (u8 i = 0; i < se->swizzle_count; i++) {
				u8 index = (se->swizzle_indices >> (i*2)) & 3;
				gb_memmove(dst + i*size, p + index*size, size);
			}
			return;
		}
	}
	/* fallthrough */
	case Ast_IndexExpr:
	case Ast_DerefExpr:
	case Ast_Implicit: {
		Type *t = run_type_of(expr);
		if (expr->kind == Ast_IndexExpr && base_type(t)->kind == Type_Tuple) {
			// NOTE: `value, ok := m[key]`
			Type *map_type = nullptr;
			u8 *m = nullptr;
			if (!run_map_of_index(f, expr, &map_type, &m)) {
				run_fail(expr, "#run cannot run %s yet", expr_to_string(expr));
				return;
			}
			if (m == nullptr || run_stopped(f)) {
				return;
			}
			u8 *key = run_map_key(f, map_type, expr->IndexExpr.index);
			u8 *value = run_stopped(f) ? nullptr : run_map_get(f, map_type, m, key, expr);
			if (run_stopped(f)) {
				return;
			}
			Type *tuple = base_type(t);
			gb_zero_size(dst, run_size_of(t));
			if (value != nullptr) {
				gb_memmove(dst + type_offset_of(tuple, 0, nullptr), value, run_size_of(tuple->Tuple.variables[0]->type));
			}
			run_store(tuple->Tuple.variables[1]->type, dst + type_offset_of(tuple, 1, nullptr), value != nullptr);
			return;
		}
		u8 *p = run_address(f, expr);
		if (p != nullptr && !run_stopped(f)) {
			gb_memmove(dst, p, run_size_of(t));
		}
		return;
	}
	case Ast_UnaryExpr:
		run_unary(f, expr, dst);
		return;
	case Ast_BinaryExpr:
		run_binary(f, expr, dst);
		return;
	case Ast_CallExpr:
		run_call_expression(f, expr, dst);
		return;
	case Ast_CompoundLit:
		run_compound(f, run_type_of(expr), expr, dst);
		return;
	case Ast_ProcLit:
		*cast(u8 **)dst = run_procedure_value(expr->ProcLit.decl);
		return;
	case Ast_SliceExpr: {
		ast_node(se, SliceExpr, expr);
		Type *t = run_type_of(se->expr);
		u8 *p = nullptr;
		if (is_type_pointer(t)) {
			run_evaluate(f, se->expr, cast(u8 *)&p);
			t = type_deref(t);
		} else {
			p = run_address(f, se->expr);
		}
		if (p == nullptr) {
			run_fail(expr, "#run dereferenced nil");
			return;
		}
		i64 low  = se->low  != nullptr ? run_evaluate_integer(f, se->low)  : 0;
		i64 high = se->high != nullptr ? run_evaluate_integer(f, se->high) : 0;
		if (run_stopped(f)) {
			return;
		}
		Type *bt = base_type(t);
		u8 *data = nullptr;
		Type *elem = nullptr;
		if (bt->kind == Type_MultiPointer) {
			data = *cast(u8 **)p;
			elem = bt->MultiPointer.elem;
			if (se->high == nullptr) {
				*cast(u8 **)dst = data + low * run_size_of(elem);
				return;
			}
			if (low > high) {
				run_fail(expr, "#run sliced out of range: %lld..<%lld", cast(long long)low, cast(long long)high);
				return;
			}
		} else {
			isize count = run_sequence(t, p, &data, &elem);
			if (count < 0) {
				run_fail(expr, "#run cannot slice %s yet", type_to_string(t));
				return;
			}
			if (se->high == nullptr) {
				high = count;
			}
			if (low < 0 || low > high || (high > count && run_checks_bounds(f))) {
				run_fail(expr, "#run sliced out of range: %lld..<%lld of %lld", cast(long long)low, cast(long long)high, cast(long long)count);
				return;
			}
		}
		*cast(u8 **)dst = data + low * run_size_of(elem);
		*cast(isize *)(dst + build_context.int_size) = cast(isize)(high - low);
		return;
	}
	case Ast_TypeCast: {
		ast_node(tc, TypeCast, expr);
		Type *t = run_type_of(expr);
		if (tc->token.kind == Token_transmute) {
			Type *from = run_type_of(tc->expr);
			u8 *tmp = run_alloc(from);
			run_evaluate(f, tc->expr, tmp);
			gb_memmove(dst, tmp, gb_min(run_size_of(t), run_size_of(from)));
		} else {
			run_evaluate_to(f, tc->expr, t, dst);
		}
		return;
	}
	case Ast_AutoCast:
		run_evaluate_to(f, expr->AutoCast.expr, run_type_of(expr), dst);
		return;
	case Ast_TernaryIfExpr: {
		ast_node(te, TernaryIfExpr, expr);
		run_evaluate_to(f, run_evaluate_bool(f, te->cond) ? te->x : te->y, run_type_of(expr), dst);
		return;
	}
	case Ast_TernaryWhenExpr: {
		ast_node(te, TernaryWhenExpr, expr);
		bool cond = te->cond->tav.value().kind == ExactValue_Bool && te->cond->tav.value().value_bool;
		run_evaluate_to(f, cond ? te->x : te->y, run_type_of(expr), dst);
		return;
	}
	case Ast_TypeAssertion:
		run_type_assertion(f, expr, dst);
		return;
	case Ast_OrElseExpr: {
		ast_node(oe, OrElseExpr, expr);
		Type *t = run_type_of(expr);
		Type *lt = nullptr;
		u8 *lp = nullptr;
		u8 *value = run_alloc(t);
		if (run_optional(f, oe->x, value, &lt, &lp)) {
			gb_memmove(dst, value, run_size_of(t));
		} else {
			run_evaluate_to(f, oe->y, t, dst);
		}
		return;
	}
	case Ast_OrReturnExpr: {
		ast_node(re, OrReturnExpr, expr);
		Type *lt = nullptr;
		u8 *lp = nullptr;
		if (run_optional(f, re->expr, run_type_of(expr) != nullptr ? dst : nullptr, &lt, &lp) || run_stopped(f)) {
			return;
		}
		if (f->results != nullptr) {
			isize last = f->results->Tuple.variables.count-1;
			Entity *e = f->results->Tuple.variables[last];
			if (e->token.string.len == 0 || is_blank_ident(e->token)) {
				gb_zero_size(f->result_data, run_size_of(f->results));
			}
			run_convert(f, e->type, f->result_data + type_offset_of(f->results, last, nullptr), lt, lp, expr);
			if (f->return_data != nullptr) {
				gb_memmove(f->return_data, f->result_data, run_size_of(f->results));
			}
		}
		f->pending = RunFlow_Return;
		return;
	}
	case Ast_OrBranchExpr: {
		ast_node(ob, OrBranchExpr, expr);
		Type *lt = nullptr;
		u8 *lp = nullptr;
		if (run_optional(f, ob->expr, run_type_of(expr) != nullptr ? dst : nullptr, &lt, &lp) || run_stopped(f)) {
			return;
		}
		f->branch_label = ob->label != nullptr ? entity_of_node(ob->label) : nullptr;
		f->pending = ob->token.kind == Token_or_break ? RunFlow_Break : RunFlow_Continue;
		return;
	}
	case Ast_SelectorCallExpr:
		run_evaluate(f, expr->SelectorCallExpr.call, dst);
		return;
	case Ast_Uninit:
		return;
	}
	run_fail(expr, "#run cannot run %.*s yet", LIT(ast_strings[expr->kind]));
}


gb_internal RunFlow run_defers(RunFrame *f, isize count, RunFlow flow) {
	while (f->defers.count > count) {
		RunDefer d = array_pop(&f->defers);
		RunFlow pending = f->pending;
		Entity *label = f->branch_label;
		f->pending = RunFlow_Next;
		if (d.stmt != nullptr) {
			if (run_statement(f, d.stmt) == RunFlow_Error) {
				flow = RunFlow_Error;
			}
		} else {
			Array<Type *> no_types = {};
			Array<u8 *> no_args = {};
			run_call(f, d.procedure, d.type, d.args, no_types, no_args, nullptr, d.call);
		}
		f->pending = pending;
		f->branch_label = label;
	}
	return run_current_lane.failed ? RunFlow_Error : flow;
}

gb_internal RunFlow run_scope(RunFrame *f, Slice<Ast *> const &stmts) {
	isize defer_count = f->defers.count;
	u8 *context = f->context;
	bool owned = f->context_owned;
	f->context_owned = false;
	RunFlow flow = RunFlow_Next;
	for (Ast *stmt : stmts) {
		flow = run_statement(f, stmt);
		if (flow != RunFlow_Next) {
			break;
		}
	}
	flow = run_defers(f, defer_count, flow);
	f->context = context;
	f->context_owned = owned;
	return flow;
}

gb_internal Entity *run_label_of(Ast *label) {
	if (label == nullptr) {
		return nullptr;
	}
	if (label->kind == Ast_Label) {
		return entity_of_node(label->Label.name);
	}
	return entity_of_node(label);
}

// Whether a `break` or `continue` in flight is for the statement with `label`, which it then takes
gb_internal bool run_takes_branch(RunFrame *f, Ast *label) {
	if (f->branch_label == nullptr) {
		return true;
	}
	if (f->branch_label == run_label_of(label)) {
		f->branch_label = nullptr;
		return true;
	}
	return false;
}

// Of a loop's body: true to go on with the loop, false with `flow` what the loop gives
gb_internal bool run_loop_flow(RunFrame *f, Ast *label, RunFlow *flow) {
	switch (*flow) {
	case RunFlow_Break:
		if (run_takes_branch(f, label)) {
			*flow = RunFlow_Next;
		}
		return false;
	case RunFlow_Continue:
		if (run_takes_branch(f, label)) {
			*flow = RunFlow_Next;
			return true;
		}
		return false;
	case RunFlow_Next:
		return true;
	}
	return false;
}

gb_internal void run_assign(RunFrame *f, Ast *lhs, Type *t, u8 *value) {
	if (is_blank_ident(lhs)) {
		return;
	}
	Type *lt = run_type_of(lhs);
	Ast *target = unparen_expr(lhs);
	if (target->kind == Ast_IndexExpr && run_is_soa(type_deref(run_type_of(target->IndexExpr.expr)))) {
		// NOTE: `soa[i] = value` scatters the element's fields to their columns
		Type *st = run_type_of(target->IndexExpr.expr);
		Type *bt = base_type(type_deref(st));
		u8 *soa = nullptr;
		if (is_type_pointer(st)) {
			run_evaluate(f, target->IndexExpr.expr, cast(u8 *)&soa);
		} else {
			soa = run_lvalue_address(f, target->IndexExpr.expr);
		}
		i64 index = run_evaluate_integer(f, target->IndexExpr.index);
		if (run_stopped(f)) {
			return;
		}
		Type *elem = base_type(bt->Struct.soa_elem);
		if (soa == nullptr || elem->kind != Type_Struct || index < 0 || index >= run_soa_capacity(bt, soa)) {
			run_fail(lhs, "#run cannot write the #soa element %s", expr_to_string(lhs));
			return;
		}
		u8 *element = run_alloc(elem);
		run_convert(f, elem, element, t, value, lhs);
		type_set_offsets(elem);
		for (isize column = 0; column < run_soa_column_count(bt); column++) {
			gb_memmove(run_soa_element_field(bt, soa, column, index), element + elem->Struct.offsets[column], run_size_of(elem->Struct.fields[column]->type));
		}
		return;
	}
	u8 *p = run_lvalue_address(f, lhs);
	if (!run_stopped(f)) {
		run_convert(f, lt, p, t, value, lhs);
	}
}

gb_internal RunFlow run_assign_statement(RunFrame *f, Ast *stmt) {
	ast_node(as, AssignStmt, stmt);
	if (as->op.kind == Token_Eq) {
		if (as->lhs.count > 1 && as->rhs.count == 1) {
			Type *t = run_type_of(as->rhs[0]);
			u8 *p = run_alloc(t);
			run_evaluate(f, as->rhs[0], p);
			for_array(i, as->lhs) {
				run_assign(f, as->lhs[i], t->Tuple.variables[i]->type, p + type_offset_of(t, i, nullptr));
			}
			return RunFlow_Next;
		}
		auto types = array_make<Type *>(run_stack_allocator(), as->lhs.count);
		auto values = array_make<u8 *>(run_stack_allocator(), as->lhs.count);
		for_array(i, as->lhs) {
			Type *t = is_blank_ident(as->lhs[i]) ? run_type_of(as->rhs[i]) : run_type_of(as->lhs[i]);
			types[i] = t;
			values[i] = run_alloc(t);
			run_evaluate_to(f, as->rhs[i], t, values[i]);
		}
		for_array(i, as->lhs) {
			run_assign(f, as->lhs[i], types[i], values[i]);
		}
		return RunFlow_Next;
	}
	TokenKind op = cast(TokenKind)(cast(i32)as->op.kind - (Token_AddEq - Token_Add));
	Type *t = run_type_of(as->lhs[0]);
	if (op == Token_CmpAnd || op == Token_CmpOr) {
		bool x = run_evaluate_bool(f, as->lhs[0]);
		bool r = op == Token_CmpAnd ? (x && run_evaluate_bool(f, as->rhs[0])) : (x || run_evaluate_bool(f, as->rhs[0]));
		if (!run_stopped(f)) {
			u8 *p = run_lvalue_address(f, as->lhs[0]);
			if (!run_stopped(f)) run_store(t, p, r);
		}
		return RunFlow_Next;
	}
	u8 *p = run_lvalue_address(f, as->lhs[0]);
	bool is_shift = op == Token_Shl || op == Token_Shr;
	Type *rt = is_shift ? run_type_of(as->rhs[0]) : t;
	u8 *b = run_alloc(rt);
	run_evaluate_to(f, as->rhs[0], rt, b);
	if (!run_stopped(f)) {
		run_arithmetic(op, t, p, rt, b, p, stmt);
	}
	return RunFlow_Next;
}

gb_internal RunFlow run_value_declaration(RunFrame *f, Ast *stmt) {
	ast_node(vd, ValueDecl, stmt);
	if (!vd->is_mutable) {
		return RunFlow_Next;
	}
	if (vd->values.count == 1 && vd->names.count > 1) {
		Type *t = run_type_of(vd->values[0]);
		u8 *p = run_alloc(t);
		run_evaluate(f, vd->values[0], p);
		for_array(i, vd->names) {
			Entity *e = entity_of_node(vd->names[i]);
			if (e == nullptr || is_blank_ident(vd->names[i])) {
				continue;
			}
			u8 *data = run_make_local(f, e);
			run_convert(f, e->type, data, t->Tuple.variables[i]->type, p + type_offset_of(t, i, nullptr), vd->names[i]);
		}
		return RunFlow_Next;
	}
	for_array(i, vd->names) {
		Entity *e = entity_of_node(vd->names[i]);
		Ast *value = i < vd->values.count ? vd->values[i] : nullptr;
		if (e == nullptr || is_blank_ident(vd->names[i])) {
			if (value != nullptr) {
				run_evaluate_to(f, value, nullptr, nullptr);
			}
			continue;
		}
		if (e->flags & EntityFlag_Static) {
			RunLane *r = &run_current_lane;
			bool thread_local_variable = e->Variable.thread_local_model.len != 0;
			PtrMap<Entity *, u8 *> *globals = thread_local_variable ? &r->thread_locals : &run_shared.globals;
			if (map_get(globals, e) != nullptr) {
				continue;
			}
			u8 *data = run_global(e, stmt);
			if (run_stopped(f)) return RunFlow_Error;
			if (value != nullptr && value->kind != Ast_Uninit) {
				r->permanent += 1;
				run_evaluate_to(f, value, e->type, data);
				r->permanent -= 1;
			}
			if (thread_local_variable && r->group == nullptr) {
				u8 **initial = map_get(&run_shared.thread_local_initializers, e);
				memcpy(*initial, data, run_size_of(e->type));
			}
			continue;
		}
		u8 *data = run_make_local(f, e);
		if (value != nullptr && value->kind != Ast_Uninit) {
			run_evaluate_to(f, value, e->type, data);
		}
	}
	return RunFlow_Next;
}

// NOTE: a `#unroll for` runs as the range loop it unrolls; its values are variables, as the checker declares them
// Width is in bytes for string and code units for string16.
gb_internal isize run_decode_range_rune(u8 const *data, isize count, bool wide, bool reverse, Rune *rune) {
	*rune = GB_RUNE_INVALID;
	if (wide) {
		u16 const *units = cast(u16 const *)data;
		u16 unit = reverse ? units[count-1] : units[0];
		if (unit < 0xd800 || unit >= 0xe000) {
			*rune = unit;
			return 1;
		}
		if (count < 2) return 1;
		u16 high = reverse ? units[count-2] : unit;
		u16 low = reverse ? unit : units[1];
		bool pair = high >= 0xd800 && high < 0xdc00 && low >= 0xdc00 && low < 0xe000;
		if (pair) *rune = 0x10000 + ((high-0xd800) << 10) + (low-0xdc00);
		return pair || (reverse && unit >= 0xdc00) ? 2 : 1;
	}

	if (!reverse) {
		isize width = utf8_decode(data, count, rune);
		return width > 0 ? width : 1;
	}
	if (data[count-1] < 0x80) {
		*rune = data[count-1];
		return 1;
	}
	isize start = count-1;
	isize limit = gb_max(count-4, cast(isize)0);
	while (start > limit && (data[start] & 0xc0) == 0x80) start -= 1;
	isize width = utf8_decode(data+start, count-start, rune);
	if (width > 0 && width == count-start) return width;
	*rune = GB_RUNE_INVALID;
	return 1;
}

gb_internal RunFlow run_range(RunFrame *f, Ast *stmt, Ast *label, Ast *val0, Ast *val1, Ast *range_expr, Ast *loop_body, bool reverse) {
	bool by_reference = false;
	if (val0 != nullptr && val0->kind == Ast_UnaryExpr && val0->UnaryExpr.op.kind == Token_And) {
		by_reference = true;
		val0 = val0->UnaryExpr.expr;
	}
	Entity *e0 = val0 != nullptr && !is_blank_ident(val0) ? entity_of_node(val0) : nullptr;
	Entity *e1 = val1 != nullptr && !is_blank_ident(val1) ? entity_of_node(val1) : nullptr;
	Ast *expr = unparen_expr(range_expr);

	isize defer_count = f->defers.count;
	RunFlow flow = RunFlow_Next;
	auto iterate = [&](u8 *value, Type *value_type, u64 index, Type *index_type) -> bool {
		RunIteration iteration = run_iteration_begin(f);
		defer (run_iteration_end(f, iteration));
		if (e0 != nullptr) {
			if (by_reference) {
				run_bind(f, e0, value);
			} else {
				u8 *data = run_make_local(f, e0);
				run_convert(f, e0->type, data, value_type, value, stmt);
			}
		}
		if (e1 != nullptr) {
			u8 *data = run_make_local(f, e1);
			run_store(index_type != nullptr ? index_type : e1->type, data, index);
		}
		flow = run_statement(f, loop_body);
		return run_loop_flow(f, label, &flow);
	};

	if (expr->kind == Ast_BinaryExpr && (expr->BinaryExpr.op.kind == Token_RangeHalf || expr->BinaryExpr.op.kind == Token_RangeFull || expr->BinaryExpr.op.kind == Token_Ellipsis)) {
		Type *t = e0 != nullptr ? e0->type : run_type_of(expr->BinaryExpr.left);
		u8 *lo = run_alloc(t);
		u8 *hi = run_alloc(t);
		run_evaluate_to(f, expr->BinaryExpr.left, t, lo);
		run_evaluate_to(f, expr->BinaryExpr.right, t, hi);
		if (run_stopped(f)) {
			return RunFlow_Error;
		}
		bool inclusive = expr->BinaryExpr.op.kind != Token_RangeHalf;
		if (is_type_float(core_type(t))) {
			run_fail(expr, "#run cannot range over floats yet");
			return RunFlow_Error;
		}
		bool is_signed = run_is_signed(t);
		u64 a = run_load(t, lo);
		u64 b = run_load(t, hi);
		auto before = [&](u64 x, u64 y) -> bool { return is_signed ? cast(i64)x < cast(i64)y : x < y; };
		if (!inclusive && !before(a, b)) {
			return RunFlow_Next;
		}
		if (inclusive && before(b, a)) {
			return RunFlow_Next;
		}
		u64 last = inclusive ? b : b - 1;
		u64 count = last - a + 1;
		u8 *value = run_alloc(t);
		for (u64 i = 0; i < count; i++) {
			u64 v = reverse ? last - i : a + i;
			run_store(t, value, v);
			if (!iterate(value, t, i, t_int)) {
				break;
			}
		}
		return run_current_lane.failed ? RunFlow_Error : run_defers(f, defer_count, flow);
	}

	if (expr->tav.mode == Addressing_Type) {
		Type *et = base_type(expr->tav.type);
		if (et->kind != Type_Enum) {
			run_fail(expr, "#run cannot range over %s yet", type_to_string(expr->tav.type));
			return RunFlow_Error;
		}
		u8 *value = run_alloc(expr->tav.type);
		isize count = et->Enum.fields.count;
		for (isize i = 0; i < count; i++) {
			isize k = reverse ? count-1-i : i;
			run_store(expr->tav.type, value, run_exact_bits(et->Enum.fields[k]->Constant.value));
			if (!iterate(value, expr->tav.type, cast(u64)k, t_int)) {
				break;
			}
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}

	Type *t = run_type_of(expr);
	if (base_type(t)->kind == Type_Tuple) {
		// NOTE: an iterator call, `(value, ok)` or `(value, index, ok)`, called again until ok is false
		Type *tuple = base_type(t);
		isize count = tuple->Tuple.variables.count;
		if (by_reference) {
			run_fail(expr, "#run cannot range by reference over an iterator yet");
			return RunFlow_Error;
		}
		u8 *result = run_alloc(t);
		for (;;) {
			RunIteration iteration = run_iteration_begin(f);
			defer (run_iteration_end(f, iteration));
			run_evaluate(f, expr, result);
			if (run_stopped(f)) {
				return RunFlow_Error;
			}
			Type *ok_type = tuple->Tuple.variables[count-1]->type;
			if (run_load(ok_type, result + type_offset_of(tuple, count-1, nullptr)) == 0) {
				break;
			}
			if (e0 != nullptr) {
				u8 *data = run_make_local(f, e0);
				run_convert(f, e0->type, data, tuple->Tuple.variables[0]->type, result + type_offset_of(tuple, 0, nullptr), stmt);
			}
			if (e1 != nullptr && count == 3) {
				u8 *data = run_make_local(f, e1);
				run_convert(f, e1->type, data, tuple->Tuple.variables[1]->type, result + type_offset_of(tuple, 1, nullptr), stmt);
			}
			flow = run_statement(f, loop_body);
			if (!run_loop_flow(f, label, &flow)) {
				break;
			}
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}
	u8 *p = nullptr;
	if (is_type_pointer(t)) {
		run_evaluate(f, expr, cast(u8 *)&p);
		t = type_deref(t);
	} else {
		p = run_address(f, expr);
	}
	if (run_stopped(f)) {
		return RunFlow_Error;
	}
	Type *bt = base_type(t);
	if (bt->kind == Type_BitSet) {
		u8 *value = run_alloc(bt->BitSet.elem);
		u64 n = 0;
		i64 last = bt->BitSet.upper - bt->BitSet.lower;
		for (i64 i = 0; i <= last; i++) {
			i64 bit = reverse ? last-i : i;
			if (run_bit_set_has(t, p, bit)) {
				run_store(bt->BitSet.elem, value, cast(u64)(bt->BitSet.lower + bit));
				if (!iterate(value, bt->BitSet.elem, n++, t_int)) {
					break;
				}
			}
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}
	if (bt->kind == Type_Map) {
		// NOTE: `for key, value in m` and `for key, &value in m`, over the cells that hold a key
		Ast *value_name = val1;
		bool value_by_reference = false;
		if (value_name != nullptr && value_name->kind == Ast_UnaryExpr && value_name->UnaryExpr.op.kind == Token_And) {
			value_by_reference = true;
			value_name = value_name->UnaryExpr.expr;
		}
		Entity *key_entity = e0;
		Entity *value_entity = value_name != nullptr && !is_blank_ident(value_name) ? entity_of_node(value_name) : nullptr;
		if (by_reference) {
			run_fail(expr, "#run cannot range over a map's keys by reference");
			return RunFlow_Error;
		}
		u64 data = *cast(u64 *)p;
		u64 capacity = data != 0 ? 1ull << (data & 63) : 0;
		for (u64 i = 0; i < capacity; i++) {
			u8 *key = nullptr;
			u8 *value = nullptr;
			if (!run_map_cell(t, p, i, &key, &value)) {
				continue;
			}
			RunIteration iteration = run_iteration_begin(f);
			defer (run_iteration_end(f, iteration));
			if (key_entity != nullptr) {
				gb_memmove(run_make_local(f, key_entity), key, run_size_of(bt->Map.key));
			}
			if (value_entity != nullptr) {
				if (value_by_reference) {
					run_bind(f, value_entity, value);
				} else {
					gb_memmove(run_make_local(f, value_entity), value, run_size_of(bt->Map.value));
				}
			}
			flow = run_statement(f, loop_body);
			if (!run_loop_flow(f, label, &flow)) {
				break;
			}
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}
	if (run_is_soa(bt)) {
		if (by_reference) {
			run_fail(expr, "#run cannot range by reference over an #soa value yet");
			return RunFlow_Error;
		}
		i64 count = run_soa_count(bt, p);
		u8 *value = run_alloc(bt->Struct.soa_elem);
		for (i64 i = 0; i < count; i++) {
			i64 k = reverse ? count-1-i : i;
			if (!run_soa_gather(bt, p, k, value, expr) || !iterate(value, bt->Struct.soa_elem, cast(u64)k, t_int)) {
				break;
			}
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}
	if (bt == t_string || bt == t_string16) {
		String s = run_string(p);
		bool wide = bt == t_string16;
		u8 *value = run_alloc(t_rune);
		for (isize cursor = reverse ? s.len : 0; reverse ? cursor > 0 : cursor < s.len;) {
			Rune rune;
			isize width = reverse ?
			              run_decode_range_rune(s.text, cursor, wide, true, &rune) :
			              run_decode_range_rune(s.text+cursor*(wide ? 2 : 1), s.len-cursor, wide, false, &rune);
			isize index = reverse ? cursor-width : cursor;
			*cast(Rune *)value = rune;
			if (!iterate(value, t_rune, cast(u64)index, t_int)) break;
			cursor += reverse ? -width : width;
		}
		return run_current_lane.failed ? RunFlow_Error : flow;
	}
	u8 *data = nullptr;
	Type *elem = nullptr;
	isize count = run_sequence(t, p, &data, &elem);
	if (count < 0) {
		run_fail(expr, "#run cannot range over %s yet", type_to_string(t));
		return RunFlow_Error;
	}
	i64 size = run_size_of(elem);
	i64 min_index = bt->kind == Type_EnumeratedArray ? exact_value_to_i64(*bt->EnumeratedArray.min_value) : 0;
	Type *index_type = bt->kind == Type_EnumeratedArray ? bt->EnumeratedArray.index : t_int;
	for (isize i = 0; i < count; i++) {
		isize k = reverse ? count-1-i : i;
		if (!iterate(data + k*size, elem, cast(u64)(k + min_index), index_type)) {
			break;
		}
	}
	return run_current_lane.failed ? RunFlow_Error : flow;
}

gb_internal bool run_case_matches(RunFrame *f, Type *tag_type, u8 *tag, Ast *e) {
	Ast *c = unparen_expr(e);
	if (tag_type == nullptr) {
		return run_evaluate_bool(f, c);
	}
	if (c->kind == Ast_BinaryExpr && (c->BinaryExpr.op.kind == Token_RangeHalf || c->BinaryExpr.op.kind == Token_RangeFull || c->BinaryExpr.op.kind == Token_Ellipsis)) {
		u8 *lo = run_alloc(tag_type);
		u8 *hi = run_alloc(tag_type);
		run_evaluate_to(f, c->BinaryExpr.left, tag_type, lo);
		run_evaluate_to(f, c->BinaryExpr.right, tag_type, hi);
		return run_compare(Token_GtEq, tag_type, tag, lo, e) &&
		       run_compare(c->BinaryExpr.op.kind == Token_RangeHalf ? Token_Lt : Token_LtEq, tag_type, tag, hi, e);
	}
	u8 *v = run_alloc(tag_type);
	run_evaluate_to(f, c, tag_type, v);
	return !run_stopped(f) && run_equal(tag_type, tag, v, e);
}

gb_internal RunFlow run_switch_statement(RunFrame *f, Ast *stmt) {
	ast_node(ss, SwitchStmt, stmt);
	isize defer_count = f->defers.count;
	RunFlow flow = RunFlow_Next;
	if (ss->init != nullptr) {
		flow = run_statement(f, ss->init);
		if (flow != RunFlow_Next) {
			return run_defers(f, defer_count, flow);
		}
	}
	Type *tag_type = ss->tag != nullptr ? run_type_of(ss->tag) : nullptr;
	u8 *tag = nullptr;
	if (ss->tag != nullptr) {
		tag = run_alloc(tag_type);
		run_evaluate(f, ss->tag, tag);
	}
	Slice<Ast *> clauses = ss->body->BlockStmt.stmts;
	isize matched = -1;
	isize default_clause = -1;
	for (isize i = 0; i < clauses.count && matched < 0 && !run_stopped(f); i++) {
		ast_node(cc, CaseClause, clauses[i]);
		if (cc->list.count == 0) {
			default_clause = i;
		}
		for (Ast *e : cc->list) {
			if (run_case_matches(f, tag_type, tag, e)) {
				matched = i;
				break;
			}
		}
	}
	if (run_stopped(f)) {
		return run_defers(f, defer_count, RunFlow_Error);
	}
	if (matched < 0) {
		matched = default_clause;
	}
	for (isize i = matched; i >= 0 && i < clauses.count; i++) {
		flow = run_scope(f, clauses[i]->CaseClause.stmts);
		if (flow != RunFlow_Fallthrough) {
			break;
		}
		flow = RunFlow_Next;
	}
	if (flow == RunFlow_Break && run_takes_branch(f, ss->label)) {
		flow = RunFlow_Next;
	}
	return run_defers(f, defer_count, flow);
}

gb_internal RunFlow run_type_switch_statement(RunFrame *f, Ast *stmt) {
	ast_node(ts, TypeSwitchStmt, stmt);
	ast_node(as, AssignStmt, ts->tag);
	Ast *lhs = as->lhs[0];
	bool by_reference = lhs->kind == Ast_UnaryExpr && lhs->UnaryExpr.op.kind == Token_And;
	Ast *x = as->rhs[0];
	Type *xt = run_type_of(x);
	u8 *p = run_address(f, x);
	if (run_stopped(f)) {
		return RunFlow_Error;
	}
	if (is_type_pointer(xt)) {
		p = *cast(u8 **)p;
		xt = type_deref(xt);
	}
	Type *variant = nullptr;
	u8 *data = p;
	if (is_type_any(xt)) {
		data = *cast(u8 **)p;
		variant = data != nullptr ? run_type_of_typeid(*cast(u64 *)(p + 8)) : nullptr;
	} else {
		variant = run_union_variant(xt, p);
	}
	Slice<Ast *> clauses = ts->body->BlockStmt.stmts;
	isize matched = -1;
	isize default_clause = -1;
	bool deref_shim = false;
	for (isize i = 0; i < clauses.count && matched < 0; i++) {
		ast_node(cc, CaseClause, clauses[i]);
		if (cc->list.count == 0) {
			default_clause = i;
		}
		for (Ast *e : cc->list) {
			Type *ct = e->tav.mode == Addressing_Type ? e->tav.type : nullptr;
			bool is_nil = ct == nullptr || is_type_untyped_nil(ct);
			if (is_nil && variant == nullptr) {
				matched = i;
				break;
			}
			if (!is_nil && variant != nullptr) {
				if (are_types_identical(ct, variant)) {
					matched = i;
					break;
				}
				if (!is_type_any(xt)) {
					Type *vt = type_info_variant_shim_type(base_type(xt), ct);
					if (vt != nullptr && are_types_identical(vt, variant)) {
						matched = i;
						deref_shim = cc->list.count == 1;
						break;
					}
				}
			}
		}
	}
	if (matched < 0) {
		matched = default_clause;
	}
	if (matched < 0) {
		return RunFlow_Next;
	}
	ast_node(cc, CaseClause, clauses[matched]);
	if (Entity *e = cc->implicit_entity) {
		bool single = cc->list.count == 1 && variant != nullptr && (deref_shim || are_types_identical(e->type, variant));
		u8 *source = single ? (deref_shim ? *cast(u8 **)data : data) : p;
		if (by_reference) {
			run_bind(f, e, source);
		} else {
			u8 *local = run_make_local(f, e);
			gb_memmove(local, source, run_size_of(e->type));
		}
	}
	RunFlow flow = run_scope(f, cc->stmts);
	if (flow == RunFlow_Break && run_takes_branch(f, ts->label)) {
		flow = RunFlow_Next;
	}
	return flow;
}

gb_internal RunFlow run_return_statement(RunFrame *f, Ast *stmt) {
	ast_node(rs, ReturnStmt, stmt);
	defer ({
		if (f->return_data != nullptr && !run_stopped(f)) {
			gb_memmove(f->return_data, f->result_data, run_size_of(f->results));
		}
	});
	if (rs->results.count == 0 || f->results == nullptr) {
		return RunFlow_Return;
	}
	Type *results = f->results;
	if (rs->results.count == 1 && results->Tuple.variables.count > 1) {
		Type *t = run_type_of(rs->results[0]);
		u8 *p = run_alloc(t);
		run_evaluate(f, rs->results[0], p);
		for_array(i, results->Tuple.variables) {
			run_convert(f, results->Tuple.variables[i]->type, f->result_data + type_offset_of(results, i, nullptr),
			            t->Tuple.variables[i]->type, p + type_offset_of(t, i, nullptr), stmt);
		}
		return run_stopped(f) ? RunFlow_Error : RunFlow_Return;
	}
	// NOTE: every result is made before any is written, as a result may be named and read by a later one
	auto values = array_make<u8 *>(run_stack_allocator(), rs->results.count);
	for_array(i, rs->results) {
		Type *t = results->Tuple.variables[i]->type;
		values[i] = run_alloc(t);
		run_evaluate_to(f, rs->results[i], t, values[i]);
	}
	for_array(i, rs->results) {
		gb_memmove(f->result_data + type_offset_of(results, i, nullptr), values[i], run_size_of(results->Tuple.variables[i]->type));
	}
	return run_stopped(f) ? RunFlow_Error : RunFlow_Return;
}

gb_internal RunFlow run_statement_flow(RunFrame *f, RunFlow flow) {
	if (run_current_lane.failed) {
		return RunFlow_Error;
	}
	if (f->pending != RunFlow_Next) {
		flow = f->pending;
		f->pending = RunFlow_Next;
	}
	return flow;
}

gb_internal RunFlow run_statement_node(RunFrame *f, Ast *stmt);

// NOTE: a statement's #bounds_check and #no_bounds_check hold within it, as the backends build it
gb_internal RunFlow run_statement(RunFrame *f, Ast *stmt) {
	if (stmt->state_flags == 0) {
		return run_statement_node(f, stmt);
	}
	u16 prev = f->state_flags;
	f->state_flags = run_state_flags(prev, stmt->state_flags);
	RunFlow flow = run_statement_node(f, stmt);
	f->state_flags = prev;
	return flow;
}

gb_internal RunFlow run_statement_node(RunFrame *f, Ast *stmt) {
	if (run_current_lane.failed) {
		return RunFlow_Error;
	}
	run_current_lane.node = stmt;
	switch (stmt->kind) {
	case Ast_EmptyStmt:
	case Ast_BadStmt:
	case Ast_UsingStmt:
		return RunFlow_Next;
	case Ast_ExprStmt: {
		Ast *expr = unparen_expr(stmt->ExprStmt.expr);
		if (expr->kind == Ast_CallExpr && expr->CallExpr.proc->kind == Ast_BasicDirective &&
		    expr->CallExpr.proc->BasicDirective.name.string == "insert") {
			for (Ast *s : expr->CallExpr.run_code) {
				RunFlow flow = run_statement(f, s);
				if (flow != RunFlow_Next) {
					return flow;
				}
			}
			return RunFlow_Next;
		}
		run_evaluate_to(f, expr, nullptr, nullptr);
		return run_statement_flow(f, RunFlow_Next);
	}
	case Ast_AssignStmt:
		return run_statement_flow(f, run_assign_statement(f, stmt));
	case Ast_ValueDecl:
		return run_statement_flow(f, run_value_declaration(f, stmt));
	case Ast_BlockStmt: {
		RunFlow flow = run_scope(f, stmt->BlockStmt.stmts);
		if (flow == RunFlow_Break && stmt->BlockStmt.label != nullptr && f->branch_label == run_label_of(stmt->BlockStmt.label)) {
			f->branch_label = nullptr;
			flow = RunFlow_Next;
		}
		return flow;
	}
	case Ast_IfStmt: {
		ast_node(is, IfStmt, stmt);
		isize defer_count = f->defers.count;
		RunFlow flow = RunFlow_Next;
		if (is->init != nullptr) {
			flow = run_statement(f, is->init);
		}
		if (flow == RunFlow_Next) {
			bool cond = run_evaluate_bool(f, is->cond);
			flow = run_statement_flow(f, RunFlow_Next);
			if (flow == RunFlow_Next) {
				if (cond) {
					flow = run_statement(f, is->body);
				} else if (is->else_stmt != nullptr) {
					flow = run_statement(f, is->else_stmt);
				}
			}
		}
		if (flow == RunFlow_Break && is->label != nullptr && f->branch_label == run_label_of(is->label)) {
			f->branch_label = nullptr;
			flow = RunFlow_Next;
		}
		return run_defers(f, defer_count, flow);
	}
	case Ast_WhenStmt: {
		ast_node(ws, WhenStmt, stmt);
		if (ws->determined_cond) {
			return run_statement(f, ws->body);
		} else if (ws->else_stmt != nullptr) {
			return run_statement(f, ws->else_stmt);
		}
		return RunFlow_Next;
	}
	case Ast_ForStmt: {
		ast_node(fs, ForStmt, stmt);
		isize defer_count = f->defers.count;
		RunFlow flow = RunFlow_Next;
		if (fs->init != nullptr) {
			flow = run_statement(f, fs->init);
		}
		while (flow == RunFlow_Next) {
			RunIteration iteration = run_iteration_begin(f);
			if (fs->cond != nullptr) {
				bool cond = run_evaluate_bool(f, fs->cond);
				flow = run_statement_flow(f, RunFlow_Next);
				if (!cond || flow != RunFlow_Next) {
					run_iteration_end(f, iteration);
					break;
				}
			}
			flow = run_statement(f, fs->body);
			if (!run_loop_flow(f, fs->label, &flow)) {
				run_iteration_end(f, iteration);
				break;
			}
			if (fs->post != nullptr) {
				flow = run_statement(f, fs->post);
			}
			run_iteration_end(f, iteration);
		}
		return run_defers(f, defer_count, flow);
	}
	case Ast_RangeStmt: {
		ast_node(rs, RangeStmt, stmt);
		isize defer_count = f->defers.count;
		Ast *val0 = rs->vals.count > 0 ? rs->vals[0] : nullptr;
		Ast *val1 = rs->vals.count > 1 ? rs->vals[1] : nullptr;
		return run_defers(f, defer_count, run_range(f, stmt, rs->label, val0, val1, rs->expr, rs->body, rs->reverse));
	}
	case Ast_UnrollRangeStmt: {
		ast_node(rs, UnrollRangeStmt, stmt);
		isize defer_count = f->defers.count;
		return run_defers(f, defer_count, run_range(f, stmt, nullptr, rs->val0, rs->val1, rs->expr, rs->body, false));
	}
	case Ast_SwitchStmt:
		return run_switch_statement(f, stmt);
	case Ast_TypeSwitchStmt:
		return run_type_switch_statement(f, stmt);
	case Ast_ReturnStmt:
		return run_statement_flow(f, run_return_statement(f, stmt));
	case Ast_DeferStmt: {
		RunDefer d = {};
		d.stmt = stmt->DeferStmt.stmt;
		array_add(&f->defers, d);
		return RunFlow_Next;
	}
	case Ast_BranchStmt: {
		ast_node(bs, BranchStmt, stmt);
		f->branch_label = bs->label != nullptr ? entity_of_node(bs->label) : nullptr;
		switch (bs->token.kind) {
		case Token_break:       return RunFlow_Break;
		case Token_continue:    return RunFlow_Continue;
		case Token_fallthrough: return RunFlow_Fallthrough;
		}
		break;
	}
	}
	run_fail(stmt, "#run cannot run %.*s yet", LIT(ast_strings[stmt->kind]));
	return RunFlow_Error;
}


struct RunGuarded {
	RunFrame *frame;
	Ast *     expr;
	Type *    type;
	u8 *      value;
};

// The context every directive starts from, `runtime.default_context()`, made by the first one to run
gb_internal void run_default_context(void) {
	RunLane *r = &run_current_lane;
	Entity *e = scope_lookup_current(global_checker_ptr.load()->info.runtime_package->scope, string_interner_insert(str_lit("default_context")));
	GB_ASSERT(e != nullptr && e->kind == Entity_Procedure);
	u8 *context = run_alloc_permanent(run_size_of(t_context));
	RunFrame frame = run_make_frame();
	Array<Type *> no_types = {};
	Array<u8 *> no_args = {};
	r->permanent += 1;
	run_call(&frame, run_procedure_of_entity(e, nullptr), e->type, nullptr, no_types, no_args, context, nullptr);
	r->permanent -= 1;
	array_free(&frame.locals);
	array_free(&frame.defers);
	if (!r->failed) {
		r->context = context;
	}
}

gb_internal void run_guarded_evaluate(RunGuarded *g) {
	if (run_current_lane.context == nullptr) {
		run_default_context();
		if (run_current_lane.failed) {
			return;
		}
		g->frame->context = run_current_lane.context;
	}
	run_evaluate_to(g->frame, g->expr, g->type, g->value);
}

#if defined(GB_SYSTEM_WINDOWS)
gb_internal LONG run_crash_filter(EXCEPTION_POINTERS *e) {
	DWORD code = e->ExceptionRecord->ExceptionCode;
	if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_INT_DIVIDE_BY_ZERO &&
	    code != EXCEPTION_STACK_OVERFLOW && code != EXCEPTION_ILLEGAL_INSTRUCTION) {
		return EXCEPTION_CONTINUE_SEARCH;
	}
	return EXCEPTION_EXECUTE_HANDLER;
}

// Convert faults from interpreted execution into directive errors.
gb_internal u32 run_guarded(RunGuarded *g) {
	__try {
		run_guarded_evaluate(g);
	} __except (run_crash_filter(GetExceptionInformation())) {
		return cast(u32)GetExceptionCode();
	}
	return 0;
}
#else
gb_global thread_local sigjmp_buf *run_fault_jmp = nullptr;
gb_global thread_local int run_fault_signal = 0;

gb_internal void run_signal_handler(int sig) {
	if (run_fault_jmp != nullptr) {
		run_fault_signal = sig;
		siglongjmp(*run_fault_jmp, 1);
	}
	signal(sig, SIG_DFL);
	raise(sig);
}

gb_internal void run_install_signal_handlers(void) {
	gb_local_persist std::atomic<bool> installed{false};
	if (!installed.exchange(true)) {
		struct sigaction sa = {};
		sa.sa_handler = run_signal_handler;
		sigemptyset(&sa.sa_mask);
		sa.sa_flags = SA_NODEFER;
		sigaction(SIGSEGV, &sa, nullptr);
		sigaction(SIGBUS, &sa, nullptr);
		sigaction(SIGFPE, &sa, nullptr);
		sigaction(SIGILL, &sa, nullptr);
	}
}

gb_internal u32 run_guarded(RunGuarded *g) {
	run_install_signal_handlers();
	sigjmp_buf buf;
	sigjmp_buf *prev = run_fault_jmp;
	run_fault_jmp = &buf;
	run_fault_signal = 0;
	u32 fault = 0;
	if (sigsetjmp(buf, 1) == 0) {
		run_guarded_evaluate(g);
	} else {
		fault = cast(u32)run_fault_signal;
	}
	run_fault_jmp = prev;
	return fault;
}
#endif

gb_internal void run_initialize(void) {
	RunLane *r = &run_current_lane;
	if (r->stack != nullptr) {
		return;
	}
#if defined(GB_SYSTEM_WINDOWS)
	r->stack = cast(u8 *)VirtualAlloc(nullptr, RUN_STACK_RESERVE, MEM_RESERVE, PAGE_NOACCESS);
#else
	void *mapped = mmap(nullptr, RUN_STACK_RESERVE, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	r->stack = mapped == MAP_FAILED ? nullptr : cast(u8 *)mapped;
#endif
	GB_ASSERT_MSG(r->stack != nullptr, "#run: unable to reserve memory");
	map_init(&r->thread_locals);
	map_init(&run_shared.thread_local_initializers);
	map_init(&run_shared.globals);
	map_init(&run_shared.type_infos);
	map_init(&run_shared.types);
	map_init(&run_shared.procedures);
	map_init(&run_shared.procedure_values);
	map_init(&run_shared.foreign);
	map_init(&run_shared.selections);
	map_init(&run_shared.map_infos);
	map_init(&run_shared.map_cell_infos);
	map_init(&run_shared.constant_texts);
	map_init(&run_shared.constant_texts_utf16);
	map_init(&run_shared.default_bytes);
	map_init(&run_shared.constant_bytes);
	ptr_set_init(&run_shared.initialized);
}

gb_internal String run_write_value(Type *type, u8 *data, gbString *error);

// Runs `expr`, checked, and gives what it made in `text`, or false with the error reported at `site`
gb_internal bool run_interpret(Ast *expr, Type *type, RunResultKind kind, Ast *site, String *text) {
	RunLane *r = &run_current_lane;
	if (global_error_collector.count.load() > 0) {
		return false;
	}
	mutex_lock(&run_shared.mutex);
	defer (mutex_unlock(&run_shared.mutex));
	u64 start = build_context.show_timings ? time_stamp_time_now() : 0;
	isize timing_index = r->directive_timings.count;
	if (build_context.show_more_timings) {
		// Record entry order, including directives run while checking callees.
		r->directive_timings.allocator = heap_allocator();
		array_add(&r->directive_timings, RunDirectiveTiming{ast_token(site).pos, 0});
	}
	r->nesting += 1;
	run_initialize();
	bool prev_failed = r->failed;
	gbString prev_error = r->error;
	TokenPos prev_error_pos = r->error_pos;
	Ast *prev_node = r->node;
	r->failed = false;
	r->error = nullptr;
	r->error_pos = {};
	isize mark = r->stack_used;
	isize depth = r->depth;
	isize permanent = r->permanent;

	RunFrame frame = run_make_frame();
	frame.context = r->context;
	u8 *value = type != nullptr ? run_alloc(type) : nullptr;
	RunGuarded g = {&frame, expr, type, value};
	r->node = expr;
	u32 code = run_guarded(&g);
	if (code != 0 && !r->failed) {
		run_fail(r->node, "#run crashed with exception 0x%08x", cast(unsigned)code);
	}
	r->depth = depth;
	r->permanent = permanent;
	if (!r->failed && frame.pending != RunFlow_Next) {
		run_fail(expr, "#run left its expression with or_return, or_break or or_continue");
	}

	bool ok = !r->failed;
	if (ok) {
		switch (kind) {
		case RunResult_None:
			*text = {};
			break;
		case RunResult_Value: {
			gbString error = nullptr;
			*text = run_write_value(type, value, &error);
			if (error != nullptr) {
				::error(site, "#run cannot write its value, of type %s, as Odin code: %s", type_to_string(type), error);
				ok = false;
			}
			break;
		}
		case RunResult_Code:
			*text = copy_string(permanent_allocator(), run_string(value));
			break;
		}
	} else if (r->error != nullptr) {
		TokenPos pos = r->error_pos.file_id != 0 ? r->error_pos : ast_token(site).pos;
		ERROR_BLOCK();
		::error(pos, "%s", r->error);
		if (pos.file_id != ast_token(site).pos.file_id || pos.offset != ast_token(site).pos.offset) {
			error_line("\tin the #run at %s\n", token_pos_to_string(ast_token(site).pos));
		}
	}
	array_free(&frame.locals);
	array_free(&frame.defers);
	run_release(mark);
	r->failed = prev_failed;
	r->error = prev_error;
	r->error_pos = prev_error_pos;
	r->node = prev_node;
	r->nesting -= 1;
	if (build_context.show_timings) {
		u64 elapsed = time_stamp_time_now() - start;
		if (r->nesting == 0) r->ticks += elapsed;
		if (build_context.show_more_timings) r->directive_timings[timing_index].ticks = elapsed;
	}
	r->count += 1;
	return ok;
}
