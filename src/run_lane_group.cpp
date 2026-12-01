struct RunLaneGroup {
#if defined(GB_SYSTEM_WINDOWS)
	SRWLOCK lock;
	CONDITION_VARIABLE wait;
#else
	pthread_mutex_t lock;
	pthread_cond_t wait;
#endif
	isize count;
	isize arrived;
	isize finished;
	u64 generation;
	u64 word;
	bool failed;
	u8 *entry;
	Type *entry_type;
	u8 *data;
	Ast *call;
	Entity *default_temp_data;
	Entity *destroy_default_temp;
	Entity *destroy_os_temp;
	bool inherit_default_temp;
};

gb_internal void run_lane_group_lock(RunLaneGroup *group) {
#if defined(GB_SYSTEM_WINDOWS)
	AcquireSRWLockExclusive(&group->lock);
#else
	pthread_mutex_lock(&group->lock);
#endif
}

gb_internal void run_lane_group_unlock(RunLaneGroup *group) {
#if defined(GB_SYSTEM_WINDOWS)
	ReleaseSRWLockExclusive(&group->lock);
#else
	pthread_mutex_unlock(&group->lock);
#endif
}

gb_internal void run_lane_group_wake_all(RunLaneGroup *group) {
#if defined(GB_SYSTEM_WINDOWS)
	WakeAllConditionVariable(&group->wait);
#else
	pthread_cond_broadcast(&group->wait);
#endif
}

gb_internal void run_lane_group_sleep(RunLaneGroup *group) {
#if defined(GB_SYSTEM_WINDOWS)
	SleepConditionVariableSRW(&group->wait, &group->lock, INFINITE, 0);
#else
	pthread_cond_wait(&group->wait, &group->lock);
#endif
}

gb_internal bool run_lane_wait(Ast *at) {
	RunLane *lane = &run_current_lane;
	RunLaneGroup *group = lane->group;
	if (group == nullptr) return true;
	run_lane_group_lock(group);
	u64 generation = group->generation;
	if (group->finished == 0 && !group->failed && ++group->arrived == group->count) {
		group->generation += 1;
		group->arrived = 0;
		run_lane_group_wake_all(group);
	}
	while (generation == group->generation && group->finished == 0 && !group->failed) {
		run_lane_group_sleep(group);
	}
	bool advanced = generation != group->generation;
	bool failed = group->failed;
	run_lane_group_unlock(group);
	if (!advanced) {
		if (failed) {
			lane->cancelled = true;
			lane->failed = true;
		} else {
			run_fail(at, "#run lane returned before the other lanes reached their barrier");
		}
	}
	return advanced;
}

gb_internal bool run_lane_prepare(PtrSet<DeclInfo *> *prepared, DeclInfo *decl, Ast *at) {
	if (ptr_set_update(prepared, decl)) return true;
	if (!run_check_body(decl, at)) return false;
	RunBytecodeProcedure *p = run_bytecode_lower(decl);
	if (p == nullptr || run_current_lane.failed) return false;
	for (RunBytecodeInstruction const &inst : p->code) {
		switch (inst.op) {
		case RunBytecode_Call: {
			RunBytecodeCall *site = cast(RunBytecodeCall *)run_bytecode_inline_operand(inst);
			if (site->callee_offset >= 0) break;
			if (site->decl != nullptr && !run_lane_prepare(prepared, site->decl, site->node)) return false;
			if (!run_bytecode_resolve_call(site, nullptr)) return false;
			break;
		}
		case RunBytecode_DeferCall: {
			RunBytecodeCall *site = cast(RunBytecodeCall *)run_bytecode_inline_operand(inst);
			Entity *deferred = site->deferred_entity->Procedure.deferred_procedure.entity;
			if (run_procedure_of_entity(deferred, site->node) == nullptr) return false;
			if (!deferred->Procedure.is_foreign && !run_lane_prepare(prepared, deferred->decl_info, site->node)) return false;
			break;
		}
		case RunBytecode_Pointer: {
			u8 *value = cast(u8 *)run_bytecode_inline_operand(inst);
			if (value == nullptr) break;
			DeclInfo **target = map_get(&run_shared.procedures, value);
			if (target != nullptr && !run_lane_prepare(prepared, *target, at)) return false;
			break;
		}
		case RunBytecode_Convert: {
			RunBytecodeOperation const *conversion = cast(RunBytecodeOperation *)p->extras[inst.flags];
			if (is_type_any(conversion->to) && !is_type_any(conversion->from)) {
				run_type_info(default_type(conversion->from));
			}
			break;
		}
		case RunBytecode_Global: {
			RunBytecodeGlobal *global = cast(RunBytecodeGlobal *)run_bytecode_inline_operand(inst);
			Entity *e = global->entity;
			if (global->address != nullptr) break;
			Ast *init = e->decl_info != nullptr ? e->decl_info->init_expr : nullptr;
			if ((e->flags & EntityFlag_Static) != 0 ||
			    (init != nullptr && init->tav.mode != Addressing_Constant && map_get(&run_shared.globals, e) == nullptr &&
			     !run_can_prepare_global(e, init))) {
				break;
			}
			u8 *address = run_global(e, global->node);
			if (run_current_lane.failed) return false;
			if (e->Variable.thread_local_model.len == 0) global->address = address;
			break;
		}
		case RunBytecode_StaticDeclaration: {
			Ast *stmt = cast(Ast *)run_bytecode_inline_operand(inst);
			AstValueDecl &value = stmt->ValueDecl;
			if (value.values.count != 0 && value.values[0]->kind != Ast_Uninit &&
			    value.values[0]->tav.mode != Addressing_Constant) break;
			RunFrame frame = {};
			frame.context = run_current_lane.context;
			run_value_declaration(&frame, stmt);
			if (run_current_lane.failed) return false;
			break;
		}
		default:
			break;
		}
	}
	return true;
}

gb_internal void run_lane_entry(RunLane *lane) {
	RunLaneGroup *group = lane->group;
	RunFrame frame = {};
	frame.context = lane->context;
	u8 *args[] = {cast(u8 *)&group->data};
	Array<Type *> no_types = {};
	Array<u8 *> no_args = {};
	run_call(&frame, group->entry, group->entry_type, args, no_types, no_args, nullptr, group->call);
	if (lane->lane_index == 0 || lane->failed) return;
	if (Entity *destroy = group->destroy_os_temp) {
		run_call(&frame, run_procedure_of_entity(destroy, group->call), destroy->type, nullptr, no_types, no_args, nullptr, group->call);
	}
	if (group->destroy_default_temp != nullptr && !lane->failed) {
		Entity *destroy = group->destroy_default_temp;
		if (u8 **storage = map_get(&lane->thread_locals, group->default_temp_data)) {
			u8 *destroy_args[] = {cast(u8 *)storage};
			run_call(&frame, run_procedure_of_entity(destroy, group->call), destroy->type, destroy_args, no_types, no_args, nullptr, group->call);
		}
	}
}

gb_internal u32 run_lane_guarded_entry(RunLane *lane) {
#if defined(GB_SYSTEM_WINDOWS)
	__try {
		run_lane_entry(lane);
	} __except (run_crash_filter(GetExceptionInformation())) {
		return cast(u32)GetExceptionCode();
	}
	return 0;
#else
	run_install_signal_handlers();
	sigjmp_buf buf;
	sigjmp_buf *prev = run_fault_jmp;
	run_fault_jmp = &buf;
	run_fault_signal = 0;
	u32 fault = 0;
	if (sigsetjmp(buf, 1) == 0) {
		run_lane_entry(lane);
	} else {
		fault = cast(u32)run_fault_signal;
	}
	run_fault_jmp = prev;
	return fault;
#endif
}

#if defined(GB_SYSTEM_WINDOWS)
gb_internal DWORD WINAPI run_lane_thread(void *data) {
#else
gb_internal void *run_lane_thread(void *data) {
#endif
	RunLane *lane = cast(RunLane *)data;
	RunLaneGroup *group = lane->group;
	run_active_lane = lane;
	run_compiler_scratch = &lane->scratch;
	run_compiler_permanent = &lane->compiler_permanent;
	if (lane->stack == nullptr) {
		run_fail(group->call, "#run unable to reserve memory for lane %td", lane->lane_index);
	} else {
		if (group->inherit_default_temp) {
			u8 *temp = run_global(group->default_temp_data, group->call);
			Type *allocator = nullptr;
			u8 *slot = run_field_at(lane->context, t_context, 1, &allocator);
			run_set_pointer(slot, allocator, 1, temp);
		}
		if (!lane->failed) {
			u32 fault = run_lane_guarded_entry(lane);
			if (fault != 0) run_fail(lane->node, "#run faulted with exception 0x%08x", cast(unsigned)fault);
		}
	}
	run_lane_group_lock(group);
	group->failed |= lane->failed;
	group->finished += 1;
	run_lane_group_wake_all(group);
	run_lane_group_unlock(group);
	return 0;
}

gb_internal bool run_lane_collective(u8 *context, u8 *entry, u8 *data, Ast *at, bool allow_preparation_miss) {
	RunLane *owner = &run_current_lane;
	if (owner->group != nullptr) {
		run_fail(at, "#run cannot start a lane group from inside another group");
		return false;
	}
	DeclInfo **target = entry != nullptr ? map_get(&run_shared.procedures, entry) : nullptr;
	if (target == nullptr) {
		run_fail(at, "#run lanes require an Odin procedure");
		return false;
	}
	DeclInfo *decl = *target;
	if (!run_check_body(decl, at)) return false;
	Type *entry_type = decl->proc->proc_info->type;
	isize count = 1;
	if (run_bytecode_initialized && owner->nesting == 1 && current_thread_index() == 0) {
		count = build_context.thread_count_explicit
		      ? build_context.thread_count
		      : gb_clamp(build_context.affinity.core_count, cast(isize)1, cast(isize)16);
	}
	if (count == 1) {
		RunFrame frame = {};
		frame.context = context;
		u8 *args[] = {cast(u8 *)&data};
		Array<Type *> no_types = {};
		Array<u8 *> no_args = {};
		run_call(&frame, entry, entry_type, args, no_types, no_args, nullptr, at);
		return !owner->failed;
	}

	PtrSet<DeclInfo *> prepared = {};
	ptr_set_init(&prepared);
	defer (ptr_set_destroy(&prepared));
	if (!run_lane_prepare(&prepared, decl, at)) return false;
	// Allocator and assertion procedures can be called indirectly through context.
	isize context_size = run_size_of(t_context);
	for (isize offset = 0; offset+8 <= context_size; offset += 8) {
		u8 *value;
		memcpy(&value, context+offset, 8);
		if (value == nullptr) continue;
		DeclInfo **procedure = map_get(&run_shared.procedures, value);
		if (procedure != nullptr && !run_lane_prepare(&prepared, *procedure, at)) return false;
	}
	AstPackage *runtime = global_checker_ptr.load()->info.runtime_package;
	Entity *temp = scope_lookup_current(runtime->scope, string_interner_insert(str_lit("global_default_temp_allocator_data")));
	bool inherit_temp = false;
	Entity *destroy_temp = nullptr;
	if (temp != nullptr) {
		Type *allocator = nullptr;
		u8 *slot = run_field_at(context, t_context, 1, &allocator);
		u8 *data = *cast(u8 **)run_field_at(slot, allocator, 1, nullptr);
		inherit_temp = data == run_global(temp, at);
		destroy_temp = scope_lookup_current(runtime->scope, string_interner_insert(str_lit("default_temp_allocator_destroy")));
	}
	Entity *destroy_os_temp = nullptr;
	if (AstPackage *os = try_get_core_package(&global_checker_ptr.load()->info, str_lit("os"))) {
		for (auto const &entry : run_shared.thread_local_initializers) {
			if (entry.key->pkg == os && entry.key->token.string == "global_default_temp_allocator_arenas") {
				destroy_os_temp = scope_lookup_current(os->scope, string_interner_insert(str_lit("temp_allocator_fini")));
				break;
			}
		}
	}
	Entity *finalizers[] = {destroy_temp, destroy_os_temp};
	for (Entity *finalizer : finalizers) {
		if (finalizer == nullptr) continue;
		run_procedure_of_entity(finalizer, at);
		if (!run_lane_prepare(&prepared, finalizer->decl_info, at)) return false;
	}
	if (owner->failed) return false;
	thread_pool_wait();

	RunLaneGroup group = {};
#if !defined(GB_SYSTEM_WINDOWS)
	pthread_mutex_init(&group.lock, nullptr);
	pthread_cond_init(&group.wait, nullptr);
	defer (pthread_cond_destroy(&group.wait));
	defer (pthread_mutex_destroy(&group.lock));
#endif
	group.count = count;
	group.entry = entry;
	group.entry_type = entry_type;
	group.data = data;
	group.call = at;
	group.default_temp_data = temp;
	group.destroy_default_temp = destroy_temp;
	group.destroy_os_temp = destroy_os_temp;
	group.inherit_default_temp = inherit_temp;
	RunLane *workers = cast(RunLane *)gb_alloc(heap_allocator(), (count-1)*gb_size_of(RunLane));
#if defined(GB_SYSTEM_WINDOWS)
	HANDLE *threads = gb_alloc_array(heap_allocator(), HANDLE, count-1);
#else
	pthread_t *threads = gb_alloc_array(heap_allocator(), pthread_t, count-1);
#endif
	isize started = 0;
	for (isize i = 0; i < count-1; i++) {
		RunLane *lane = &workers[i];
		lane->group = &group;
		lane->lane_index = i+1;
#if defined(GB_SYSTEM_WINDOWS)
		lane->stack = cast(u8 *)VirtualAlloc(nullptr, RUN_STACK_RESERVE, MEM_RESERVE, PAGE_NOACCESS);
#else
		void *mapped = mmap(nullptr, RUN_STACK_RESERVE, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		lane->stack = mapped == MAP_FAILED ? nullptr : cast(u8 *)mapped;
#endif
		lane->context = cast(u8 *)gb_alloc(heap_allocator(), context_size);
		memcpy(lane->context, context, context_size);
		lane->scratch.minimum_block_size = RUN_LANE_ARENA_BLOCK;
		lane->scratch.custom_arena = true;
		lane->compiler_permanent.minimum_block_size = RUN_LANE_ARENA_BLOCK;
		lane->compiler_permanent.custom_arena = true;
#if defined(GB_SYSTEM_WINDOWS)
		threads[i] = CreateThread(nullptr, 0, run_lane_thread, lane, 0, nullptr);
		bool thread_ok = threads[i] != nullptr;
#else
		bool thread_ok = pthread_create(&threads[i], nullptr, run_lane_thread, lane) == 0;
#endif
		if (!thread_ok) {
			run_fail(at, "#run could not start lane %td", i+1);
			run_lane_group_lock(&group);
			group.failed = true;
			run_lane_group_wake_all(&group);
			run_lane_group_unlock(&group);
			break;
		}
		started += 1;
	}

	u8 *saved_context = owner->context;
	owner->preparation_miss = false;
	if (!owner->failed) {
		owner->group = &group;
		owner->context = context;
		owner->scratch.minimum_block_size = RUN_LANE_ARENA_BLOCK;
		owner->scratch.custom_arena = true;
		run_compiler_scratch = &owner->scratch;
		u32 fault = run_lane_guarded_entry(owner);
		if (fault != 0) run_fail(owner->node, "#run faulted with exception 0x%08x", cast(unsigned)fault);
		run_compiler_scratch = nullptr;
		map_destroy(&owner->selections);
		owner->selections = {};
		arena_free_all(&owner->scratch);
		owner->context = saved_context;
		owner->group = nullptr;
	}
	run_lane_group_lock(&group);
	group.failed |= owner->failed;
	group.finished += 1;
	run_lane_group_wake_all(&group);
	run_lane_group_unlock(&group);

	for (isize i = 0; i < started; i++) {
#if defined(GB_SYSTEM_WINDOWS)
		WaitForSingleObject(threads[i], INFINITE);
		CloseHandle(threads[i]);
#else
		pthread_join(threads[i], nullptr);
#endif
		RunLane *lane = &workers[i];
		if (lane->failed && !lane->cancelled && (!owner->failed || owner->cancelled ||
		    (allow_preparation_miss && owner->preparation_miss && !lane->preparation_miss))) {
			if (owner->error != nullptr) gb_string_free(owner->error);
			owner->failed = true;
			owner->cancelled = false;
			owner->preparation_miss = lane->preparation_miss;
			owner->error_pos = lane->error_pos;
			owner->error = lane->error;
			lane->error = nullptr;
		}
	}
	for (isize i = 0; i < count-1; i++) {
		RunLane *lane = &workers[i];
		if (lane->stack != nullptr) {
#if defined(GB_SYSTEM_WINDOWS)
			VirtualFree(lane->stack, 0, MEM_RELEASE);
#else
			munmap(lane->stack, RUN_STACK_RESERVE);
#endif
		}
		gb_free(heap_allocator(), lane->context);
		for (auto const &entry : lane->thread_locals) gb_free(heap_allocator(), entry.value);
		map_destroy(&lane->thread_locals);
		for (auto const &entry : lane->call_sites) gb_free(heap_allocator(), entry.value);
		map_destroy(&lane->call_sites);
		map_destroy(&lane->selections);
		arena_free_all(&lane->scratch);
		// Type data returned by compiler helpers can outlive the lane group.
		if (MemoryBlock *block = lane->compiler_permanent.curr_block) {
			while (block->prev != nullptr) block = block->prev;
			block->prev = run_shared.lane_permanent_blocks;
			run_shared.lane_permanent_blocks = lane->compiler_permanent.curr_block;
		}
		if (lane->error != nullptr) gb_string_free(lane->error);
	}
	gb_free(heap_allocator(), threads);
	gb_free(heap_allocator(), workers);
	owner->cancelled = false;
	if (allow_preparation_miss && owner->preparation_miss) {
		gb_string_free(owner->error);
		owner->error = nullptr;
		owner->error_pos = {};
		owner->failed = false;
		owner->preparation_miss = false;
		return false;
	}
	return !owner->failed;
}

gb_internal void run_lane_builtin(RunLaneBuiltin kind, u8 *context, u8 *a, u8 *b, u8 *c, u8 *dst, Ast *at) {
	RunLane *lane = &run_current_lane;
	RunLaneGroup *group = lane->group;
	switch (kind) {
	case RunLaneBuiltin_Count:
		*cast(isize *)dst = group != nullptr ? group->count : 1;
		break;
	case RunLaneBuiltin_Index:
		*cast(isize *)dst = lane->lane_index;
		break;
	case RunLaneBuiltin_Sync:
		run_lane_wait(at);
		break;
	case RunLaneBuiltin_Broadcast:
		if (group == nullptr) {
			*cast(u64 *)dst = *cast(u64 *)a;
			break;
		}
		if (lane->lane_index == 0) group->word = *cast(u64 *)a;
		if (!run_lane_wait(at)) break;
		*cast(u64 *)dst = group->word;
		run_lane_wait(at);
		break;
	case RunLaneBuiltin_Run:
		run_lane_collective(context, *cast(u8 **)a, *cast(u8 **)b, at, false);
		break;
	case RunLaneBuiltin_TryRun:
		*dst = run_lane_collective(context, *cast(u8 **)a, *cast(u8 **)b, at, true);
		break;
	case RunLaneBuiltin_PackageDeclarations:
		run_package_declarations(run_string(a), *cast(Slice<String> *)b, dst, at);
		break;
	case RunLaneBuiltin_Assertion: {
		String prefix = run_string(a), message = run_string(b);
		String file = run_string(run_field_at(c, t_source_code_location, 0, nullptr));
		i32 line = *cast(i32 *)run_field_at(c, t_source_code_location, 1, nullptr);
		i32 column = *cast(i32 *)run_field_at(c, t_source_code_location, 2, nullptr);
		run_fail(at, "#run %.*s(%d:%d) %.*s: %.*s", LIT(file), line, column, LIT(prefix), LIT(message));
		break;
	}
	case RunLaneBuiltin_None:
		GB_ASSERT(false);
		break;
	}
}
