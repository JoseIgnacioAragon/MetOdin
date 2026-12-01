// Checked procedures are lowered once. Offsets refer to native-layout values in one run-stack frame.
enum RunBytecodeOpcode : u16 {
	RunBytecode_Copy,
	RunBytecode_Zero,
	RunBytecode_Constant,
	RunBytecode_ConstantAddress,
	RunBytecode_Address,
	RunBytecode_Pointer,
	RunBytecode_Load,
	RunBytecode_Store,
	RunBytecode_Offset,
	RunBytecode_Deref,
	RunBytecode_Index,
	RunBytecode_Copy1,
	RunBytecode_Copy2,
	RunBytecode_Copy4,
	RunBytecode_Copy8,
	RunBytecode_Copy16,
	RunBytecode_Load1,
	RunBytecode_Load2,
	RunBytecode_Load4,
	RunBytecode_Load8,
	RunBytecode_Load16,
	RunBytecode_Store1,
	RunBytecode_Store2,
	RunBytecode_Store4,
	RunBytecode_Store8,
	RunBytecode_Store16,
	RunBytecode_U8,
	RunBytecode_I8,
	RunBytecode_U16,
	RunBytecode_I16,
	RunBytecode_U32,
	RunBytecode_I32,
	RunBytecode_Add,
	RunBytecode_Sub,
	RunBytecode_Mul,
	RunBytecode_And,
	RunBytecode_Or,
	RunBytecode_Xor,
	RunBytecode_AndNot,
	RunBytecode_Shl,
	RunBytecode_Shr,
	RunBytecode_Sar,
	RunBytecode_QuoU,
	RunBytecode_QuoI,
	RunBytecode_ModU,
	RunBytecode_ModI,
	RunBytecode_Eq = 47,
	RunBytecode_Ne,
	RunBytecode_LtU,
	RunBytecode_LeU,
	RunBytecode_GtU,
	RunBytecode_GeU,
	RunBytecode_LtI,
	RunBytecode_LeI,
	RunBytecode_GtI,
	RunBytecode_GeI,
	RunBytecode_Not,
	RunBytecode_Jump,
	RunBytecode_Unless,
	RunBytecode_If,
	RunBytecode_Back,
	RunBytecode_Return,
	RunBytecode_EvaluateExpression,
	RunBytecode_EvaluateAddress,
	RunBytecode_Convert,
	RunBytecode_Arithmetic,
	RunBytecode_Compare,
	RunBytecode_IsNil,
	RunBytecode_StringEqual,
	RunBytecode_Default,
	RunBytecode_Call,
	RunBytecode_Mark,
	RunBytecode_Release,
	RunBytecode_Scope,
	RunBytecode_Unscope,
	RunBytecode_Sequence,
	RunBytecode_DecodeUtf8,
	RunBytecode_Reference,
	RunBytecode_Switch,
	RunBytecode_Global,
	RunBytecode_StaticDeclaration,
	RunBytecode_NextBit,
	RunBytecode_Slice,
	RunBytecode_DeferCount,
	RunBytecode_DrainDefers,
	RunBytecode_LoadOffset1,
	RunBytecode_LoadOffset4 = 88,
	RunBytecode_LoadOffset8,
	RunBytecode_LoadOffset16,
	RunBytecode_DerefOffset,
	RunBytecode_DerefLoadPointer,
	RunBytecode_DerefLoadOffset1,
	RunBytecode_DerefLoadOffset2,
	RunBytecode_DerefLoadOffset4,
	RunBytecode_DerefLoadOffset8,
	RunBytecode_DerefLoadOffset16,
	RunBytecode_IndexLoad1,
	RunBytecode_IndexLoad2,
	RunBytecode_IndexLoad4,
	RunBytecode_IndexLoad8,
	RunBytecode_AddImm,
	RunBytecode_SubImm,
	RunBytecode_MulImm,
	RunBytecode_AndImm,
	RunBytecode_OrImm,
	RunBytecode_XorImm,
	RunBytecode_AndNotImm,
	RunBytecode_EqImm,
	RunBytecode_NeImm,
	RunBytecode_LtUImm,
	RunBytecode_LeUImm,
	RunBytecode_GtUImm,
	RunBytecode_GeUImm,
	RunBytecode_LtIImm,
	RunBytecode_LeIImm,
	RunBytecode_GtIImm,
	RunBytecode_GeIImm,
	RunBytecode_JumpEq,
	RunBytecode_JumpNe,
	RunBytecode_JumpLtU,
	RunBytecode_JumpLeU,
	RunBytecode_JumpGtU,
	RunBytecode_JumpGeU,
	RunBytecode_JumpLtI,
	RunBytecode_JumpLeI,
	RunBytecode_JumpGtI,
	RunBytecode_JumpGeI,
	RunBytecode_JumpEqImm,
	RunBytecode_JumpNeImm,
	RunBytecode_JumpLtUImm,
	RunBytecode_JumpLeUImm,
	RunBytecode_JumpGtUImm,
	RunBytecode_JumpGeUImm,
	RunBytecode_JumpLtIImm,
	RunBytecode_JumpLeIImm,
	RunBytecode_JumpGtIImm,
	RunBytecode_JumpGeIImm,
	RunBytecode_UnlessByte,
	RunBytecode_IfByte,
	RunBytecode_IncrementAndJumpIfLessSigned,
	RunBytecode_IncrementAndJumpIfLessUnsigned,
	RunBytecode_BitIn = 144,
	RunBytecode_BitNotIn,
	RunBytecode_BitInZero,
	RunBytecode_IntegerConvert,
	RunBytecode_UnionPointer,
	RunBytecode_DeferCall,
	RunBytecode_MapBegin,
	RunBytecode_MapNext,
	RunBytecode_SoaCount,
	RunBytecode_SoaLoad,
	RunBytecode_AssignStatement,
	RunBytecode_MemMove,
	RunBytecode_MemZero,
	RunBytecode_OverflowAdd,
	RunBytecode_MinMax,
	RunBytecode_SplatByte16,
	RunBytecode_SimdEqByte16,
	RunBytecode_SimdOrByte16,
	RunBytecode_SimdMinByte16,
	RunBytecode_SimdSelectByte16,
	RunBytecode_StoreOffset1,
	RunBytecode_StoreOffset4 = 166,
	RunBytecode_StoreOffset8,
	RunBytecode_StoreOffset16,
	RunBytecode_DerefStoreOffset1,
	RunBytecode_DerefStoreOffset2,
	RunBytecode_DerefStoreOffset4,
	RunBytecode_DerefStoreOffset8,
	RunBytecode_DerefStoreOffset16,
	RunBytecode_LoadWidenU8,
	RunBytecode_LoadWidenI8,
	RunBytecode_LoadWidenU16,
	RunBytecode_LoadWidenI16,
	RunBytecode_LoadWidenU32,
	RunBytecode_LoadWidenI32,
	RunBytecode_DerefWidenU8,
	RunBytecode_DerefWidenI8,
	RunBytecode_DerefWidenU16,
	RunBytecode_DerefWidenI16,
	RunBytecode_DerefWidenU32,
	RunBytecode_DerefWidenI32,
	RunBytecode_Copy8Copy8,
	RunBytecode_Copy8Copy4,
	RunBytecode_Copy4Copy8,
	RunBytecode_DecodeUtf16,
	RunBytecode_DecodeUtf8Reverse,
	RunBytecode_DecodeUtf16Reverse,
	RunBytecode_NextBitReverse,
	RunBytecode_BitRangeWide,
	RunBytecode_IndexByte,
	RunBytecode_PromotedPointer,
	RunBytecode_TypeAssertion,
	RunBytecode_KeywordHash,
	RunBytecode_Lane,
	RunBytecode_IndexWidenU8,
	RunBytecode_TokenizerReadAscii,
	RunBytecode_TokenizerAdvanceAscii,
	RunBytecode_LoadByteAt,
	RunBytecode_NoInstruction,
};
// The opcode determines which operands are frame offsets, immediates, or side table indices.
struct RunBytecodeInstruction {
	RunBytecodeOpcode op;
	u16 flags;
	i32 a, b, c;
};
static_assert(sizeof(RunBytecodeInstruction) == 16, "keep the dispatch record at 16 bytes");

struct RunLoweredInstruction {
	RunBytecodeOpcode op;
	u16 flags;
	i32 a, b, c;
	u64 value;
};

gb_internal gb_inline u64 run_bytecode_inline_operand(RunBytecodeInstruction const &inst) {
	u64 value;
	memcpy(&value, cast(u8 const *)&inst + offsetof(RunBytecodeInstruction, b), sizeof(value));
	return value;
}

struct RunBytecodeValue { i32 offset; Type *type; bool borrowed, widened; };
struct RunBytecodeBinding { i32 offset; bool indirect, widened; };
struct RunBytecodeParameter { i32 index, offset, size; };
struct RunBytecodeProcedure;
struct RunBytecodeCall {
	Ast *node;
	u8 *callee;
	Entity *foreign;
	Entity *deferred_entity;
	Type *type;
	DeclInfo *decl;
	RunBytecodeProcedure *procedure;
	RunBytecodeCall *owner_indirect;
	bool (*native_hook)(RunBytecodeCall *site, u8 *memory);
	Array<i32> arguments;
	i32 callee_offset;
	i32 snapshot;
	i32 pointers;
	i32 result;
	bool direct_ready;
	bool borrowed_arguments;
	bool zero_missing_arguments;
};
struct RunBytecodeDefer { Ast *statement; RunBytecodeCall *call; i32 deferred_calls; };
struct RunBytecodeUnionPointer {
	i32 size, tag_offset, tag_size;
	u64 tag;
	bool shared_nil;
};
struct RunBytecodeTypeAssertion {
	Ast *node;
	u64 tag;
	i32 tag_offset, tag_size, value_size, ok_offset, ok_size;
	bool any, deref_shim;
};
struct RunBytecodeGlobal { Ast *node; Entity *entity; u8 *address; };
struct RunBytecodeOperation {
	Ast *node;
	Type *to, *from;
	TokenKind token;
};
struct RunBytecodeIndex {
	Ast *node;
	i64 count, minimum, size;
	bool indirect, checked, frame_base;
};
struct RunBytecodeSlice {
	Ast *node;
	i64 count, size;
	i32 low, high;
	bool indirect, multi_pointer, checked;
};
struct RunBytecodeScope { u8 *context; isize deferred_calls; bool owned; };
struct RunBytecodeScopeEntry { i32 instruction; isize defers; };
struct RunBytecodeBitRange { i64 lower; u64 bits; i32 output; bool reverse; };
struct RunBytecodeMapRange { Type *type; i32 outputs, capacity; };
struct RunBytecodeSwitchCase { u64 low, high; i32 target; };
struct RunBytecodeSwitch { Array<RunBytecodeSwitchCase> cases; Slice<i32> dense; u64 first; i32 otherwise; bool sign; };
enum RunBytecodeTokenizerField { RunBytecodeTokenizer_Source, RunBytecodeTokenizer_Character, RunBytecodeTokenizer_Offset,
	RunBytecodeTokenizer_ReadOffset, RunBytecodeTokenizer_LineOffset, RunBytecodeTokenizer_LineCount, RunBytecodeTokenizer_FieldCount };
struct RunBytecodeTokenizerLayout {
	i32 offsets[RunBytecodeTokenizer_FieldCount];
	i32 size;
	bool checked, valid;
};
gb_global RunBytecodeTokenizerLayout run_bytecode_tokenizer_layout;
struct RunBytecodeProcedure {
	DeclInfo *decl;
	TypeProc *type;
	Array<RunBytecodeInstruction> code;
	Array<RunLoweredInstruction> lowering;
	Array<u64> extras;
	Array<u8> constants;
	Array<RunBytecodeBinding> locals;
	PtrMap<Entity *, i32> local_indices;
	Array<RunBytecodeParameter> parameters;
	i32 size, alignment, result, result_size;
	i32 return_snapshot;
	bool requires_ast, building, has_context, has_defer;
};
struct RunBytecodeBranch {
	Entity *label;
	bool loop;
	bool label_only;
	i32 break_depth, continue_depth;
	i32 scope_depth;
	Array<i32> breaks, continues, falls;
};
struct RunBytecodeLowering {
	RunBytecodeProcedure *procedure;
	Array<RunBytecodeBranch *> branches;
	Array<RunBytecodeDefer> defers;
	Array<RunBytecodeScopeEntry> scopes;
	gbAllocator scratch, permanent;
	bool may_defer;
	i32 inlined_instructions;
	i32 last_join;
	Ast *standalone_call;
	u16 flags;
};
gb_global PtrMap<DeclInfo *, RunBytecodeProcedure *> run_bytecode_procedures;
gb_global bool run_bytecode_initialized;
gb_internal void run_bytecode_statement(RunBytecodeLowering *b, Ast *node);
gb_internal RunBytecodeValue run_bytecode_expression(RunBytecodeLowering *b, Ast *node, Type *wanted = nullptr);
gb_internal i32 run_bytecode_address(RunBytecodeLowering *b, Ast *node, bool write = false);
gb_internal void run_bytecode_cleanup(RunBytecodeLowering *b, isize defer_count, isize scope_count);
gb_internal void run_bytecode_branch(RunBytecodeLowering *b, TokenKind token, Ast *label);
gb_internal void run_bytecode_return(RunBytecodeLowering *b);
gb_internal RunBytecodeProcedure *run_bytecode_lower(DeclInfo *decl);
gb_internal bool run_bytecode_has_branch_target(RunBytecodeOpcode op);
gb_internal i32 run_bytecode_slot(RunBytecodeProcedure *p, i64 size, i64 alignment = 8) {
	alignment = gb_max(alignment, cast(i64)8);
	i64 offset = align_formula(p->size, alignment);
	GB_ASSERT(offset + size < INT_MAX);
	p->size = cast(i32)(offset + gb_max(size, cast(i64)8));
	p->alignment = gb_max(p->alignment, cast(i32)alignment);
	return cast(i32)offset;
}
gb_internal i32 run_bytecode_slot(RunBytecodeProcedure *p, Type *type) {
	if (type != nullptr && is_type_untyped(type)) type = nullptr;
	return run_bytecode_slot(p, type != nullptr ? run_size_of(type) : 8, type != nullptr ? run_align_of(type) : 8);
}
gb_internal i32 run_bytecode_emit(RunBytecodeLowering *b, RunBytecodeOpcode op, i32 a = 0, i32 c0 = 0, i32 c1 = 0, u64 value = 0) {
	if (op == RunBytecode_Offset && value > INT_MAX) {
		i32 offset = run_bytecode_slot(b->procedure, 8);
		array_add(&b->procedure->lowering, RunLoweredInstruction{RunBytecode_Pointer, b->flags, offset, 0, 0, value});
		op = RunBytecode_Add;
		c1 = offset;
		value = 0;
	}
	if (op == RunBytecode_Copy || op == RunBytecode_Load || op == RunBytecode_Store) {
		RunBytecodeOpcode first = op == RunBytecode_Copy ? RunBytecode_Copy1 : op == RunBytecode_Load ? RunBytecode_Load1 : RunBytecode_Store1;
		switch (c1) {
		case 1: op = first; break;
		case 2: op = cast(RunBytecodeOpcode)(first + 1); break;
		case 4: op = cast(RunBytecodeOpcode)(first + 2); break;
		case 8: op = cast(RunBytecodeOpcode)(first + 3); break;
		case 16: op = cast(RunBytecodeOpcode)(first + 4); break;
		}
	}
	if (op == RunBytecode_EvaluateExpression || op == RunBytecode_EvaluateAddress || op == RunBytecode_StaticDeclaration || op == RunBytecode_Default ||
	    op == RunBytecode_DeferCall || op == RunBytecode_AssignStatement ||
	    (op == RunBytecode_Call && (cast(RunBytecodeCall *)value)->callee_offset >= 0)) {
		b->may_defer = true;
		for (isize i = b->scopes.count; i > 0; i--) {
			RunLoweredInstruction &scope = b->procedure->lowering[b->scopes[i-1].instruction];
			if (scope.c != 0) break;
			scope.c = 1;
		}
	}
	i32 index = cast(i32)b->procedure->lowering.count;
	array_add(&b->procedure->lowering, RunLoweredInstruction{op, b->flags, a, c0, c1, value});
	return index;
}

gb_internal i32 run_bytecode_written_size(RunLoweredInstruction const &inst) {
	RunBytecodeOpcode op = inst.op;
	static i32 const widths[] = {1, 2, 4, 8, 16};
	if (op >= RunBytecode_Copy1 && op <= RunBytecode_Copy16) return widths[op-RunBytecode_Copy1];
	if (op >= RunBytecode_Load1 && op <= RunBytecode_Load16) return widths[op-RunBytecode_Load1];
	if (op >= RunBytecode_LoadOffset1 && op <= RunBytecode_LoadOffset16) return widths[op-RunBytecode_LoadOffset1];
	if (op >= RunBytecode_DerefLoadOffset1 && op <= RunBytecode_DerefLoadOffset16) return widths[op-RunBytecode_DerefLoadOffset1];
	if (op >= RunBytecode_IndexLoad1 && op <= RunBytecode_IndexLoad8) return widths[op-RunBytecode_IndexLoad1];
	if (op == RunBytecode_Copy || op == RunBytecode_Load) return inst.c;
	if (op == RunBytecode_Zero || op == RunBytecode_Constant) return inst.b;
	if ((op >= RunBytecode_U8 && op <= RunBytecode_Not) || (op >= RunBytecode_AddImm && op <= RunBytecode_GeIImm) ||
	    (op >= RunBytecode_LoadWidenU8 && op <= RunBytecode_DerefWidenI32) ||
	    op == RunBytecode_Pointer || op == RunBytecode_Address || op == RunBytecode_ConstantAddress || op == RunBytecode_MinMax ||
	    op == RunBytecode_IndexWidenU8 || op == RunBytecode_LoadByteAt) return 8;
	return -1;
}

gb_internal void run_bytecode_copy_value(RunBytecodeLowering *b, i32 dst, RunBytecodeValue value, i32 size, bool padded = false) {
	if (size == 0 || dst == value.offset) return;
	Array<RunLoweredInstruction> *code = &b->procedure->lowering;
	if (!value.borrowed && code->count > 0 && b->last_join != code->count) {
		RunLoweredInstruction &last = (*code)[code->count-1];
		if (last.a == value.offset) {
			i32 written = run_bytecode_written_size(last);
			if (written == size || (padded && size < 8 && written == 8)) {
				last.a = dst;
				return;
			}
		}
	}
	run_bytecode_emit(b, RunBytecode_Copy, dst, value.offset, size);
}

// The address is an expression temporary owned by this read.
gb_internal void run_bytecode_load_address(RunBytecodeLowering *b, i32 dst, i32 address, i32 size) {
	RunBytecodeProcedure *p = b->procedure;
	if (p->lowering.count != 0) {
		RunLoweredInstruction &last = p->lowering[p->lowering.count-1];
		if (last.a == address) {
			if (last.op == RunBytecode_Address) {
				i32 source = last.b;
				p->lowering.count -= 1;
				run_bytecode_emit(b, RunBytecode_Copy, dst, source, size);
				return;
			}
			i32 width;
			switch (size) {
			case 1: width = 0; break;
			case 2: width = 1; break;
			case 4: width = 2; break;
			case 8: width = 3; break;
			case 16: width = 4; break;
			default: width = -1; break;
			}
			if (width >= 0) {
				RunBytecodeOpcode first = RunBytecode_NoInstruction;
				if (last.op == RunBytecode_Offset && width != 1) {
					first = RunBytecode_LoadOffset1;
					last.c = cast(i32)last.value;
					last.value = 0;
				} else if (last.op == RunBytecode_Deref || last.op == RunBytecode_DerefOffset) {
					first = RunBytecode_DerefLoadOffset1;
				} else if (last.op == RunBytecode_Index && width <= 3 && (cast(RunBytecodeIndex *)last.value)->size == size) {
					first = RunBytecode_IndexLoad1;
				}
				if (first != RunBytecode_NoInstruction) {
					last.op = cast(RunBytecodeOpcode)(first+width);
					last.a = dst;
					return;
				}
			}
		}
	}
	run_bytecode_emit(b, RunBytecode_Load, dst, address, size);
}

gb_internal void run_bytecode_store_address(RunBytecodeLowering *b, i32 address, i32 value, i32 size, bool consume = false) {
	RunBytecodeProcedure *p = b->procedure;
	RunLoweredInstruction &last = p->lowering[p->lowering.count-1];
	if (last.a == address) {
		if (last.op == RunBytecode_Address) {
			i32 dst = last.b;
			p->lowering.count -= 1;
			run_bytecode_copy_value(b, dst, {value, nullptr, !consume}, size);
			return;
		}
		i32 width;
		switch (size) {
		case 1: width = 0; break;
		case 2: width = 1; break;
		case 4: width = 2; break;
		case 8: width = 3; break;
		case 16: width = 4; break;
		default: width = -1; break;
		}
		if (width >= 0) {
			RunBytecodeOpcode first = RunBytecode_NoInstruction;
			if (last.op == RunBytecode_Offset && width != 1) {
				first = RunBytecode_StoreOffset1;
				last.c = cast(i32)last.value;
				last.value = 0;
			} else if (last.op == RunBytecode_Deref || last.op == RunBytecode_DerefOffset) {
				first = RunBytecode_DerefStoreOffset1;
			}
			if (first != RunBytecode_NoInstruction) {
				last.op = cast(RunBytecodeOpcode)(first+width);
				last.a = value;
				return;
			}
		}
	}
	run_bytecode_emit(b, RunBytecode_Store, address, value, size);
}

// Dereferencing consumes the preceding address temporary.
gb_internal void run_bytecode_dereference_address(RunBytecodeLowering *b, i32 dst, i32 address, Ast *node) {
	RunLoweredInstruction &last = b->procedure->lowering[b->procedure->lowering.count-1];
	if (last.op == RunBytecode_Address && last.a == address) {
		last = {RunBytecode_Deref, b->flags, dst, last.b, 0, cast(u64)node};
	} else {
		run_bytecode_emit(b, RunBytecode_DerefLoadPointer, dst, address, 0, cast(u64)node);
	}
}

gb_internal i32 run_bytecode_offset_address(RunBytecodeLowering *b, i32 dst, i32 address, i64 offset) {
	if (offset == 0) return address;
	RunLoweredInstruction &last = b->procedure->lowering[b->procedure->lowering.count-1];
	if (last.a == address && offset >= 0 && offset <= INT_MAX) {
		if (last.op == RunBytecode_Address && offset <= INT_MAX-last.b) {
			last.b += cast(i32)offset;
			return address;
		}
		if (last.op == RunBytecode_Deref || last.op == RunBytecode_DerefOffset) {
			if (offset <= INT_MAX-last.c) {
				last.op = RunBytecode_DerefOffset;
				last.c += cast(i32)offset;
				return address;
			}
		}
		if (last.op == RunBytecode_Offset && last.value <= cast(u64)(INT_MAX-offset)) {
			last.value += offset;
			return address;
		}
	}
	run_bytecode_emit(b, RunBytecode_Offset, dst, address, 0, cast(u64)offset);
	return dst;
}

gb_internal void run_bytecode_patch(RunBytecodeLowering *b, i32 index) {
	b->last_join = cast(i32)b->procedure->lowering.count;
	b->procedure->lowering[index].a = b->last_join;
}
gb_internal i32 run_bytecode_local_offset(RunBytecodeLowering *b, Entity *e) {
	RunBytecodeProcedure *p = b->procedure;
	i32 *index = map_get(&p->local_indices, e);
	return index != nullptr ? p->locals[*index].offset : -1;
}
gb_internal i32 run_bytecode_bind(RunBytecodeLowering *b, Entity *e) {
	i32 offset = run_bytecode_local_offset(b, e);
	if (offset >= 0) return offset;
	offset = run_bytecode_slot(b->procedure, e->type);
	map_set(&b->procedure->local_indices, e, cast(i32)b->procedure->locals.count);
	array_add(&b->procedure->locals, RunBytecodeBinding{offset});
	return offset;
}
gb_internal RunBytecodeValue run_bytecode_find_local_operand(RunBytecodeLowering *b, Ast *node, Type *wanted) {
	Ast *expr = unparen_expr(node);
	Type *cast_type = nullptr;
	if (expr->kind == Ast_CallExpr && expr->CallExpr.proc->tav.mode == Addressing_Type && expr->CallExpr.args.count == 1) {
		cast_type = run_type_of(expr);
		expr = unparen_expr(expr->CallExpr.args[0]);
	}
	if (expr->kind == Ast_Ident) {
		Entity *entity = strip_entity_wrapping(entity_of_node(expr));
		if (entity != nullptr && entity->kind == Entity_Variable && !(entity->flags & EntityFlag_Using)) {
			RunBytecodeProcedure *p = b->procedure;
			i32 *index = map_get(&p->local_indices, entity);
			if (index != nullptr && !p->locals[*index].indirect) {
				RunBytecodeBinding binding = p->locals[*index];
				Type *type = run_type_of(expr);
				if (cast_type != nullptr) {
					if (!binding.widened || !run_is_integral(core_type(cast_type)) || is_type_boolean(cast_type) ||
					    is_type_bit_set(cast_type) || is_type_different_to_arch_endianness(core_type(cast_type)) ||
					    run_size_of(cast_type) <= 1 || run_size_of(cast_type) > 8) return {-1, nullptr};
					type = cast_type;
				}
				if (wanted == nullptr || are_types_identical(base_type(type), base_type(wanted))) {
					return {binding.offset, type, true, binding.widened};
				}
			}
		}
	}
	return {-1, nullptr};
}

// The reader uses the slot before doing anything that can write to it.
gb_internal RunBytecodeValue run_bytecode_read_now(RunBytecodeLowering *b, Ast *node, Type *wanted = nullptr) {
	RunBytecodeValue local = run_bytecode_find_local_operand(b, node, wanted);
	if (local.offset >= 0) return local;
	Array<RunLoweredInstruction> *code = &b->procedure->lowering;
	isize start = code->count;
	RunBytecodeValue value = run_bytecode_expression(b, node, wanted);
	if (code->count == start+1 && b->last_join != code->count) {
		RunLoweredInstruction const &inst = (*code)[start];
		if (inst.a == value.offset && (inst.op == RunBytecode_Copy || (inst.op >= RunBytecode_Copy1 && inst.op <= RunBytecode_Copy16))) {
			value.offset = inst.b;
			value.borrowed = true;
			code->count = start;
		}
	}
	return value;
}

gb_internal RunBytecodeOperation *run_bytecode_operation(RunBytecodeLowering *b, Ast *node, Type *to = nullptr, Type *from = nullptr, TokenKind token = Token_Invalid) {
	RunBytecodeOperation *h = gb_alloc_item(b->permanent, RunBytecodeOperation);
	*h = {node, to, from, token};
	return h;
}
gb_internal bool run_bytecode_integer(Type *t) {
	return t != nullptr && run_is_integral(core_type(t)) && run_size_of(t) <= 8;
}
gb_internal bool run_bytecode_plain_integer(Type *t) {
	return run_bytecode_integer(t) && !is_type_bit_set(t) && !is_type_different_to_arch_endianness(core_type(t));
}
gb_internal i32 run_bytecode_widen(RunBytecodeLowering *b, RunBytecodeValue v, bool consume = false) {
	if (v.widened) return v.offset;
	bool sign = run_is_signed(v.type);
	if (!v.borrowed && b->procedure->lowering.count > 0) {
		RunLoweredInstruction const &last = b->procedure->lowering[b->procedure->lowering.count-1];
		if (last.a == v.offset && ((last.op == RunBytecode_Pointer && !sign) || (last.op >= RunBytecode_Eq && last.op <= RunBytecode_Not))) return v.offset;
	}
	RunBytecodeOpcode op;
	switch (run_size_of(v.type)) {
	case 1: op = sign ? RunBytecode_I8 : RunBytecode_U8; break;
	case 2: op = sign ? RunBytecode_I16 : RunBytecode_U16; break;
	case 4: op = sign ? RunBytecode_I32 : RunBytecode_U32; break;
	default: return v.offset;
	}
	RunBytecodeProcedure *p = b->procedure;
	i32 dst = run_bytecode_slot(p, 8);
	// A join can skip the last write and arrive with the value from another arm.
	if (consume && !v.borrowed && p->lowering.count != 0 && b->last_join != p->lowering.count) {
		RunLoweredInstruction &last = p->lowering[p->lowering.count-1];
		if (last.a == v.offset) {
			i32 width = (op - RunBytecode_U8)/2;
			if (last.op == RunBytecode_Copy1+width) {
				last = {op, b->flags, dst, last.b};
				return dst;
			}
			if (last.op == RunBytecode_Load1+width) {
				last.op = cast(RunBytecodeOpcode)(RunBytecode_LoadWidenU8+op-RunBytecode_U8);
				last.a = dst;
				last.c = 0;
				return dst;
			}
			if (last.op == RunBytecode_LoadOffset1+width) {
				last.op = cast(RunBytecodeOpcode)(RunBytecode_LoadWidenU8+op-RunBytecode_U8);
				last.a = dst;
				return dst;
			}
			if (last.op == RunBytecode_DerefLoadOffset1+width) {
				last.op = cast(RunBytecodeOpcode)(RunBytecode_DerefWidenU8+op-RunBytecode_U8);
				last.a = dst;
				return dst;
			}
			if (last.op == RunBytecode_IndexLoad1 && op == RunBytecode_U8) {
				last.op = RunBytecode_IndexWidenU8;
				last.a = dst;
				return dst;
			}
		}
	}
	run_bytecode_emit(b, op, dst, v.offset);
	return dst;
}
gb_internal bool run_bytecode_byte_vector16(Type *type) {
	Type *bt = base_type(type);
	return bt != nullptr && bt->kind == Type_SimdVector && bt->SimdVector.count == 16 &&
	       base_type(bt->SimdVector.elem) == t_u8;
}

gb_internal bool run_bytecode_promote_pointer(RunBytecodeLowering *b, i32 dst, RunBytecodeValue v, Type *to) {
	Selection sel = {};
	sel.index.allocator = b->scratch;
	defer (array_free(&sel.index));
	if (!lookup_subtype_polymorphic_selection(to, v.type, &sel) || sel.entity == nullptr) return false;
	if (sel.is_bit_field || sel.pseudo_field) return false;
	Type *type = type_deref(v.type);
	i64 offset = 0;
	for (i32 index : sel.index) {
		Type *bt = base_type(type);
		if (bt->kind != Type_Struct) return false;
		offset += type_offset_of(bt, index, &type);
	}
	bool load = are_types_identical(to, type);
	if (offset < 0 || offset > INT_MAX || (!load && !are_types_identical(type_deref(to), type))) return false;
	run_bytecode_emit(b, RunBytecode_PromotedPointer, dst, v.offset, cast(i32)offset, load);
	return true;
}

gb_internal RunBytecodeValue run_bytecode_convert(RunBytecodeLowering *b, RunBytecodeValue v, Type *to, Ast *node, bool consume = false) {
	if (to == nullptr || (v.type != nullptr && are_types_identical(base_type(v.type), base_type(to)))) return v;
	i32 size = cast(i32)run_size_of(to);
	if (v.type == nullptr || is_type_untyped_nil(v.type) || is_type_untyped_uninit(v.type)) {
		i32 dst = run_bytecode_slot(b->procedure, to);
		run_bytecode_emit(b, RunBytecode_Zero, dst, size);
		return {dst, to};
	}

	Type *tb = base_type(to), *fb = base_type(v.type);
	i32 from_size = cast(i32)run_size_of(v.type);
	bool subtype = (tb->kind == Type_Struct || tb->kind == Type_Pointer || fb->kind == Type_Struct || fb->kind == Type_Pointer) &&
	               check_is_assignable_to_using_subtype(v.type, to);
	if (!subtype && run_bytecode_plain_integer(to) && run_bytecode_plain_integer(v.type) && !is_type_boolean(to)) {
		if (size > from_size) {
			i32 offset = run_bytecode_widen(b, v, consume);
			return {offset, to, v.borrowed && offset == v.offset, v.widened};
		}
		if (size == from_size && !v.borrowed) return {v.offset, to};
	}
	i32 dst = run_bytecode_slot(b->procedure, to);
	if (subtype && tb->kind == Type_Pointer && fb->kind == Type_Pointer && run_bytecode_promote_pointer(b, dst, v, to)) {
		return {dst, to};
	}
	if (tb->kind == Type_Union && is_type_pointer(fb) && union_is_variant_of(tb, v.type) && size <= 32) {
		if (is_type_union_maybe_pointer(tb)) {
			run_bytecode_emit(b, RunBytecode_Copy, dst, v.offset, 8);
		} else {
			i32 tag_size = cast(i32)union_tag_size(tb);
			RunBytecodeUnionPointer *info = gb_alloc_item(b->permanent, RunBytecodeUnionPointer);
			*info = {size, cast(i32)align_formula(tb->Union.variant_block_size, tag_size), tag_size,
			         cast(u64)union_variant_index_checked(tb, v.type), tb->Union.kind == UnionType_shared_nil};
			run_bytecode_emit(b, RunBytecode_UnionPointer, dst, v.offset, 0, cast(u64)info);
		}
	} else if (run_bytecode_byte_vector16(tb) && fb == t_u8) {
		run_bytecode_emit(b, RunBytecode_SplatByte16, dst, v.offset);
	} else if (!subtype && run_bytecode_plain_integer(to) && run_bytecode_plain_integer(v.type) && !is_type_boolean(to)) {
		run_bytecode_emit(b, RunBytecode_Copy, dst, v.offset, size);
	} else if (!subtype && run_is_integral(to) && run_is_integral(v.type) &&
	           (size <= 8 || run_is_integer_128(to)) && (from_size <= 8 || run_is_integer_128(v.type))) {
		u64 format = from_size | (size << 5);
		if (run_is_signed(v.type)) format |= 1<<10;
		if (is_type_different_to_arch_endianness(v.type)) format |= 1<<11;
		if (is_type_different_to_arch_endianness(to)) format |= 1<<12;
		if (is_type_boolean(to)) format |= 1<<13;
		run_bytecode_emit(b, RunBytecode_IntegerConvert, dst, v.offset, 0, format);
	} else if ((is_type_string(tb) && !is_type_cstring(tb) && !is_type_cstring16(tb) && is_type_u8_slice(fb) && size == from_size) ||
	           (is_type_string(fb) && !is_type_cstring(fb) && !is_type_cstring16(fb) && is_type_u8_slice(tb) && size == from_size) ||
	           (!subtype &&
	            (is_type_cstring(tb) || is_type_cstring16(tb) || is_type_cstring(fb) || is_type_cstring16(fb)) &&
	            (is_type_cstring(tb) || is_type_cstring16(tb) || is_type_pointer(tb) || is_type_multi_pointer(tb) || is_type_rawptr(tb) || is_type_uintptr(tb)) &&
	            (is_type_cstring(fb) || is_type_cstring16(fb) || is_type_pointer(fb) || is_type_multi_pointer(fb) || is_type_rawptr(fb) || is_type_uintptr(fb)))) {
		run_bytecode_emit(b, RunBytecode_Copy, dst, v.offset, size);
	} else {
		run_bytecode_emit(b, RunBytecode_Convert, dst, v.offset, 0, cast(u64)run_bytecode_operation(b, node, to, v.type));
	}
	return {dst, to};
}

gb_internal void run_bytecode_emit_constant(RunBytecodeLowering *b, i32 dst, u8 const *data, i32 size) {
	if (size <= 8) {
		u64 bits = 0;
		memcpy(&bits, data, size);
		run_bytecode_emit(b, RunBytecode_Pointer, dst, 0, 0, bits);
	} else {
		Array<u8> *pool = &b->procedure->constants;
		i32 offset = cast(i32)pool->count;
		array_add_elems(pool, data, size);
		run_bytecode_emit(b, RunBytecode_Constant, dst, size, offset);
	}
}

gb_internal RunBytecodeValue run_bytecode_constant(RunBytecodeLowering *b, Ast *node, Type *type) {
	i32 dst = run_bytecode_slot(b->procedure, type);
	i32 size = cast(i32)run_size_of(type);
	i32 alignment = cast(i32)run_align_of(type);
	alignas(16) u8 inline_bytes[16] = {};
	u8 *data = size <= 16 && alignment <= 16 ? inline_bytes : cast(u8 *)gb_alloc_align(b->scratch, size, alignment);
	if (data != inline_bytes) memset(data, 0, size);
	RunFrame f = {};
	f.entity = b->procedure->decl->entity.load();
	RunLane *r = &run_current_lane;
	bool was_failed = r->failed;
	gbString previous_error = r->error;
	TokenPos previous_error_pos = r->error_pos;
	r->permanent += 1;
	if (node->tav.mode == Addressing_Constant && !is_type_any(type) && base_type(type)->kind != Type_Union) {
		run_constant(&f, type, node->tav.value(), data, node);
	} else {
		run_evaluate_to(&f, node, type, data);
	}
	r->permanent -= 1;
	if (!was_failed && r->failed) {
		if (r->error != previous_error) gb_string_free(r->error);
		r->failed = false;
		r->error = previous_error;
		r->error_pos = previous_error_pos;
		b->procedure->requires_ast = true;
	}
	run_bytecode_emit_constant(b, dst, data, size);
	if (data != inline_bytes) gb_free(b->scratch, data);
	return {dst, type};
}

gb_internal i32 run_bytecode_address(RunBytecodeLowering *b, Ast *node, bool write) {
	node = unparen_expr(node);
	RunBytecodeProcedure *p = b->procedure;
	i32 dst = run_bytecode_slot(p, 8);
	Entity *e = strip_entity_wrapping(entity_of_node(node));
	if (node->kind == Ast_Ident || (node->kind == Ast_SelectorExpr && e != nullptr &&
	    (e->kind == Entity_Procedure || (e->kind == Entity_Variable && e->Variable.is_global)))) {
		if (e != nullptr && e->kind == Entity_Variable && !(e->flags & EntityFlag_Using)) {
			if (i32 *index = map_get(&p->local_indices, e)) {
				RunBytecodeBinding const &binding = p->locals[*index];
				run_bytecode_emit(b, binding.indirect ? RunBytecode_Copy : RunBytecode_Address, dst, binding.offset, binding.indirect ? 8 : 0);
				return dst;
			}
			if (e->Variable.is_global || (e->flags & EntityFlag_Static)) {
				RunBytecodeGlobal *global = gb_alloc_item(b->permanent, RunBytecodeGlobal);
				*global = {node, e, nullptr};
				run_bytecode_emit(b, RunBytecode_Global, dst, 0, 0, cast(u64)global);
				return dst;
			}
		}
	}
	if (node->kind == Ast_DerefExpr) {
		RunBytecodeValue pointer = run_bytecode_read_now(b, node->DerefExpr.expr);
		run_bytecode_emit(b, RunBytecode_Deref, dst, pointer.offset, 0, cast(u64)node);
		return dst;
	}
	if (node->kind == Ast_SelectorExpr && node->SelectorExpr.swizzle_count == 0) {
		ast_node(se, SelectorExpr, node);
		Ast *root = unparen_expr(se->expr);
		bool imported = root->kind == Ast_Ident && entity_of_node(root) != nullptr && entity_of_node(root)->kind == Entity_ImportName;
		Type *type = run_type_of(se->expr);
		if (!imported && !run_is_soa(type_deref(type)) && root->kind != Ast_Implicit &&
		    !(root->kind == Ast_IndexExpr && run_is_soa(type_deref(run_type_of(root->IndexExpr.expr))))) {
			i32 base = run_bytecode_address(b, se->expr, write);
			if (is_type_pointer(type)) {
				run_bytecode_dereference_address(b, dst, base, node);
				base = dst;
				type = type_deref(type);
			}
			Type *struct_type = base_type(type);
			Entity *field = entity_of_node(se->selector);
			if (struct_type->kind == Type_Struct && field != nullptr && field->kind == Entity_Variable) {
				i32 index = field->Variable.field_index;
				if (index >= 0 && index < struct_type->Struct.fields.count && struct_type->Struct.fields[index] == field) {
					return run_bytecode_offset_address(b, dst, base, type_offset_of(struct_type, index, nullptr));
				}
			}
			Selection sel = run_lookup_field(node, type, se->selector->Ident.interned);
			if (sel.entity != nullptr && !sel.is_bit_field && !sel.pseudo_field) {
				for (i32 index : sel.index) {
					Type *bt = base_type(type);
					if (bt->kind == Type_Pointer) {
						run_bytecode_dereference_address(b, dst, base, node);
						base = dst;
						type = bt->Pointer.elem;
						bt = base_type(type);
					}
					Type *field = nullptr;
					i64 offset = type_offset_of(bt->kind == Type_Map ? t_raw_map : bt, index, &field);
					base = run_bytecode_offset_address(b, dst, base, offset);
					type = bt->kind == Type_Array ? bt->Array.elem : field;
				}
				return base;
			}
		}
	}
	if (node->kind == Ast_IndexExpr) {
		ast_node(ie, IndexExpr, node);
		Type *type = run_type_of(ie->expr);
		Type *bt = base_type(type_deref(type));
		if (bt->kind == Type_Array || bt->kind == Type_EnumeratedArray || bt->kind == Type_Slice || bt->kind == Type_DynamicArray ||
		    bt->kind == Type_MultiPointer || bt == t_string || bt == t_string16) {
			i32 base = run_bytecode_address(b, ie->expr, write);
			bool frame_base = false;
			if (is_type_pointer(type)) {
				i32 pointer = run_bytecode_slot(p, 8);
				run_bytecode_dereference_address(b, pointer, base, node);
				base = pointer;
			} else if (p->lowering.count > 0 && b->last_join != p->lowering.count) {
				RunLoweredInstruction const &last = p->lowering[p->lowering.count-1];
				if (last.op == RunBytecode_Address && last.a == base) {
					base = last.b;
					frame_base = true;
					p->lowering.count -= 1;
				}
			}
			RunBytecodeValue index = run_bytecode_read_now(b, ie->index);
			i32 wide = run_bytecode_plain_integer(index.type) ? run_bytecode_widen(b, index, true) : run_bytecode_convert(b, index, t_i64, node).offset;
			RunBytecodeIndex *info = gb_alloc_item(b->permanent, RunBytecodeIndex);
			*info = {};
			info->node = ie->index;
			info->frame_base = frame_base;
			info->checked = !build_context.no_bounds_check && (b->flags & StateFlag_no_bounds_check) == 0;
			Type *elem = bt == t_string16 ? t_u16 : t_u8;
			info->count = -1;
			info->indirect = true;
			switch (bt->kind) {
			case Type_Array: elem = bt->Array.elem; info->count = bt->Array.count; info->indirect = false; break;
			case Type_EnumeratedArray: elem = bt->EnumeratedArray.elem; info->count = bt->EnumeratedArray.count; info->minimum = exact_value_to_i64(*bt->EnumeratedArray.min_value); info->indirect = false; break;
			case Type_Slice: elem = bt->Slice.elem; break;
			case Type_DynamicArray: elem = bt->DynamicArray.elem; break;
			case Type_MultiPointer: elem = bt->MultiPointer.elem; info->checked = false; break;
			}
			info->size = run_size_of(elem);
			run_bytecode_emit(b, RunBytecode_Index, dst, base, wide, cast(u64)info);
			return dst;
		}
	}
	if (node->kind == Ast_Ident || node->kind == Ast_SelectorExpr || node->kind == Ast_Implicit || node->kind == Ast_IndexExpr) {
		run_bytecode_emit(b, RunBytecode_EvaluateAddress, dst, write, 0, cast(u64)node);
		return dst;
	}
	RunBytecodeValue value = run_bytecode_expression(b, node);
	run_bytecode_emit(b, RunBytecode_Address, dst, value.offset);
	return dst;
}

gb_internal RunBytecodeValue run_bytecode_binary(RunBytecodeLowering *b, TokenKind token, Type *type, RunBytecodeValue left, RunBytecodeValue right, Ast *node, bool compare, bool consume_right = false, i32 dst = -1, bool consume_left = false) {
	if (dst < 0) dst = run_bytecode_slot(b->procedure, compare ? t_bool : type);
	if (run_bytecode_plain_integer(type) && run_bytecode_plain_integer(right.type)) {
		bool sign = run_is_signed(type);
		RunBytecodeOpcode op = RunBytecode_Add;
		switch (token) {
		case Token_Add: op = RunBytecode_Add; break;
		case Token_Sub: op = RunBytecode_Sub; break;
		case Token_Mul: op = RunBytecode_Mul; break;
		case Token_And: op = RunBytecode_And; break;
		case Token_Or: op = RunBytecode_Or; break;
		case Token_Xor: op = RunBytecode_Xor; break;
		case Token_AndNot: op = RunBytecode_AndNot; break;
		case Token_Shl: op = RunBytecode_Shl; break;
		case Token_Shr: op = sign ? RunBytecode_Sar : RunBytecode_Shr; break;
		case Token_Quo: op = sign ? RunBytecode_QuoI : RunBytecode_QuoU; break;
		case Token_Mod: op = sign ? RunBytecode_ModI : RunBytecode_ModU; break;
		case Token_ModMod:
			if (sign) {
				run_bytecode_emit(b, RunBytecode_Arithmetic, dst, left.offset, right.offset,
				            cast(u64)run_bytecode_operation(b, node, type, right.type, token));
				return {dst, type};
			}
			op = RunBytecode_ModU;
			break;
		case Token_CmpEq: op = RunBytecode_Eq; break;
		case Token_NotEq: op = RunBytecode_Ne; break;
		case Token_Lt: op = sign ? RunBytecode_LtI : RunBytecode_LtU; break;
		case Token_LtEq: op = sign ? RunBytecode_LeI : RunBytecode_LeU; break;
		case Token_Gt: op = sign ? RunBytecode_GtI : RunBytecode_GtU; break;
		case Token_GtEq: op = sign ? RunBytecode_GeI : RunBytecode_GeU; break;
		default: b->procedure->requires_ast = true; break;
		}
		RunBytecodeProcedure *p = b->procedure;
		bool immediate_op = (op >= RunBytecode_Add && op <= RunBytecode_AndNot) || (op >= RunBytecode_Eq && op <= RunBytecode_GeI);
		if (consume_right && !right.borrowed && immediate_op && p->lowering.count > 0 && b->last_join != p->lowering.count) {
			RunLoweredInstruction const &last = p->lowering[p->lowering.count-1];
			if (last.op == RunBytecode_Pointer && last.a == right.offset) {
				u64 literal = last.value;
				u64 bits = run_load(right.type, cast(u8 *)&literal);
				if (bits == cast(u64)cast(i32)bits) {
					p->lowering.count -= 1;
					i32 x = run_bytecode_widen(b, left, consume_left);
					RunBytecodeOpcode imm = cast(RunBytecodeOpcode)(op <= RunBytecode_AndNot ? RunBytecode_AddImm+op-RunBytecode_Add : RunBytecode_EqImm+op-RunBytecode_Eq);
					run_bytecode_emit(b, imm, dst, x, cast(i32)bits);
					return {dst, compare ? t_bool : type};
				}
			}
		}
		i32 y = run_bytecode_widen(b, right, consume_right), x = run_bytecode_widen(b, left, consume_left);
		u64 extra = op >= RunBytecode_QuoU && op <= RunBytecode_ModI ? cast(u64)node :
		            op >= RunBytecode_Shl && op <= RunBytecode_Sar ? cast(u64)run_size_of(type)*8 : 0;
		run_bytecode_emit(b, op, dst, x, y, extra);
	} else if ((base_type(type) == t_string || base_type(type) == t_string16) && (token == Token_CmpEq || token == Token_NotEq)) {
		u64 width = base_type(type) == t_string16 ? 2 : 1;
		run_bytecode_emit(b, RunBytecode_StringEqual, dst, left.offset, right.offset, width | (token == Token_NotEq ? 4 : 0));
	} else {
		run_bytecode_emit(b, compare ? RunBytecode_Compare : RunBytecode_Arithmetic, dst, left.offset, right.offset,
		            cast(u64)run_bytecode_operation(b, node, type, right.type, token));
	}
	return {dst, compare ? t_bool : type};
}

gb_internal i32 run_bytecode_branch_value(RunBytecodeLowering *b, bool when_true, RunBytecodeValue value) {
	if (run_size_of(value.type) == 1) return run_bytecode_emit(b, when_true ? RunBytecode_IfByte : RunBytecode_UnlessByte, 0, value.offset);
	return run_bytecode_emit(b, when_true ? RunBytecode_If : RunBytecode_Unless, 0, run_bytecode_widen(b, value));
}

gb_internal i32 run_bytecode_branch_condition(RunBytecodeLowering *b, RunBytecodeValue value, bool when_true = false) {
	RunBytecodeProcedure *p = b->procedure;
	if (!value.borrowed && p->lowering.count != 0 && b->last_join != p->lowering.count) {
		RunLoweredInstruction &last = p->lowering[p->lowering.count-1];
		RunBytecodeOpcode op = last.op;
		bool immediate = op >= RunBytecode_EqImm && op <= RunBytecode_GeIImm;
		if (last.a == value.offset && (immediate || (op >= RunBytecode_Eq && op <= RunBytecode_GeI))) {
			i32 index = op - (immediate ? RunBytecode_EqImm : RunBytecode_Eq);
			i32 const inverted[] = {1, 0, 5, 4, 3, 2, 9, 8, 7, 6};
			last.op = cast(RunBytecodeOpcode)((immediate ? RunBytecode_JumpEqImm : RunBytecode_JumpEq) + (when_true ? index : inverted[index]));
			last.a = 0;
			return cast(i32)p->lowering.count-1;
		}
	}
	return run_bytecode_branch_value(b, when_true, value);
}

// Arguments that only copy existing slots can be copied directly into the callee frame.
gb_internal void run_bytecode_borrow_call_arguments(RunBytecodeLowering *b, RunBytecodeCall *site, TypeProc *type, i32 start) {
	RunBytecodeProcedure *p = b->procedure;
	isize count = site->arguments.count;
	if (count == 0 || p->lowering.count-start != count || b->last_join > start) return;
	for (isize i = 0; i < count; i++) {
		RunLoweredInstruction const &copy = p->lowering[start+i];
		Entity *param = type->params->Tuple.variables[i];
		if (param->kind != Entity_Variable || copy.a != site->arguments[i] ||
		    (copy.op != RunBytecode_Copy && (copy.op < RunBytecode_Copy1 || copy.op > RunBytecode_Copy16)) ||
		    run_bytecode_written_size(copy) != run_size_of(param->type)) return;
		for (i32 slot : site->arguments) {
			if (copy.b == slot) return;
		}
	}
	for (isize i = 0; i < count; i++) site->arguments[i] = p->lowering[start+i].b;
	p->lowering.count = start;
	site->borrowed_arguments = true;
}

gb_internal i32 run_bytecode_inline_frame_operands(RunBytecodeOpcode op) {
	if (op == RunBytecode_Jump) return 0;
	if (op == RunBytecode_Unless || op == RunBytecode_If || op == RunBytecode_UnlessByte || op == RunBytecode_IfByte ||
	    (op >= RunBytecode_JumpEqImm && op <= RunBytecode_JumpGeIImm)) return 2;
	if (op >= RunBytecode_JumpEq && op <= RunBytecode_JumpGeI) return 3;
	if ((op >= RunBytecode_Copy1 && op <= RunBytecode_I32) ||
	    (op >= RunBytecode_AddImm && op <= RunBytecode_GeIImm) ||
	    (op >= RunBytecode_LoadOffset1 && op <= RunBytecode_DerefLoadOffset16) ||
	    (op >= RunBytecode_StoreOffset1 && op <= RunBytecode_DerefWidenI32) ||
	    op == RunBytecode_Copy || op == RunBytecode_Load || op == RunBytecode_Store || op == RunBytecode_Offset ||
	    op == RunBytecode_Not || op == RunBytecode_Deref || op == RunBytecode_Address || op == RunBytecode_IntegerConvert) {
		return 2;
	}
	if ((op >= RunBytecode_Add && op <= RunBytecode_GeI) || op == RunBytecode_MinMax || op == RunBytecode_MemMove ||
	    op == RunBytecode_StringEqual || op == RunBytecode_Index || op == RunBytecode_OverflowAdd ||
	    (op >= RunBytecode_IndexLoad1 && op <= RunBytecode_IndexLoad8) || op == RunBytecode_IndexWidenU8 || op == RunBytecode_IndexByte || op == RunBytecode_LoadByteAt) {
		return 3;
	}
	if (op == RunBytecode_Zero || op == RunBytecode_Pointer || op == RunBytecode_Constant || op == RunBytecode_Return) return 1;
	return -1;
}

gb_internal bool run_bytecode_small_integer_operand(Ast *expr, Slice<Entity *> params) {
	expr = unparen_expr(expr);
	if (expr->kind == Ast_Ident) {
		for (Entity *param : params) {
			if (param->token.string == expr->Ident.token.string) return true;
		}
	}
	if (expr->kind == Ast_BasicLit) {
		Token token = expr->BasicLit.token;
		if (token.kind == Token_Rune) return token.string.len == 3 && token.string[1] < 128;
		if (token.kind != Token_Integer || token.string.len == 0 || token.string.len > 2) return false;
		for (isize i = 0; i < token.string.len; i++) {
			u8 digit = token.string[i];
			if (digit < '0' || digit > '9') return false;
		}
		return true;
	}
	return false;
}

gb_internal bool run_bytecode_simple_integer_expression(Ast *expr, Slice<Entity *> params, bool condition, i32 depth) {
	if (depth == 0) return false;
	expr = unparen_expr(expr);
	if (!condition && expr->kind == Ast_TernaryIfExpr) {
		ast_node(choice, TernaryIfExpr, expr);
		return run_bytecode_simple_integer_expression(choice->cond, params, true, depth-1) &&
		       run_bytecode_simple_integer_expression(choice->x, params, false, depth-1) &&
		       run_bytecode_simple_integer_expression(choice->y, params, false, depth-1);
	}
	if (expr->kind != Ast_BinaryExpr) return !condition && run_bytecode_small_integer_operand(expr, params);
	ast_node(binary, BinaryExpr, expr);
	TokenKind op = binary->op.kind;
	if (condition && (op == Token_CmpAnd || op == Token_CmpOr)) {
		return run_bytecode_simple_integer_expression(binary->left, params, true, depth-1) &&
		       run_bytecode_simple_integer_expression(binary->right, params, true, depth-1);
	}
	bool comparison = op == Token_CmpEq || op == Token_NotEq || op == Token_Lt || op == Token_LtEq || op == Token_Gt || op == Token_GtEq;
	bool arithmetic = op == Token_Add || op == Token_Sub || op == Token_Mul || op == Token_And || op == Token_Or || op == Token_Xor;
	Ast *left = unparen_expr(binary->left);
	Ast *right = unparen_expr(binary->right);
	return (condition ? comparison : arithmetic) && (left->kind == Ast_Ident || right->kind == Ast_Ident) &&
	       run_bytecode_small_integer_operand(left, params) && run_bytecode_small_integer_operand(right, params);
}

// Only check expressions on resolved parameters and representable literals ahead of a call.
gb_internal bool run_bytecode_can_check_integer_leaf(RunBytecodeCall *site) {
	TypeProc *type = &base_type(site->type)->Proc;
	if (type->params == nullptr || type->results == nullptr || type->has_named_results ||
	    type->results->Tuple.variables.count != 1) return false;
	Type *scalar = type->results->Tuple.variables[0]->type;
	if (scalar != t_int && scalar != t_u8) return false;
	Slice<Entity *> params = type->params->Tuple.variables;
	for (Entity *param : params) {
		if (param->kind != Entity_Variable || param->type != scalar || param->token.string == "_") return false;
	}
	ProcDeclInfo *proc = site->decl->proc;
	if (!mutex_try_lock(&proc->proc_checked_mutex)) return false;
	defer (mutex_unlock(&proc->proc_checked_mutex));
	if (proc->proc_checked_state.load() != ProcCheckedState_Unchecked) return false;
	ProcInfo *queued = proc->queued_info.load();
	Ast *body = queued != nullptr ? queued->body : nullptr;
	if (body == nullptr || body->kind != Ast_BlockStmt || body->BlockStmt.stmts.count != 1) return false;
	Ast *statement = body->BlockStmt.stmts[0];
	if (statement->kind != Ast_ReturnStmt || statement->ReturnStmt.results.count != 1) return false;
	return run_bytecode_simple_integer_expression(statement->ReturnStmt.results[0], params, false, 4);
}

gb_internal bool run_bytecode_inline_leaf_call(RunBytecodeLowering *b, RunBytecodeCall *site) {
	DeclInfo *decl = site->decl;
	if (decl->proc == nullptr) return false;
	if (decl->proc->proc_checked_state.load() != ProcCheckedState_Checked) {
		if (!run_bytecode_can_check_integer_leaf(site) || !run_check_body(decl, site->node)) return false;
	}
	if (decl->proc->proc_info == nullptr || decl->proc->proc_info->body == nullptr) return false;
	RunBytecodeProcedure **found = map_get(&run_bytecode_procedures, decl);
	RunBytecodeProcedure *callee = found != nullptr ? *found : nullptr;
	if (callee == nullptr) {
		Ast *body = decl->proc->proc_info->body;
		if (body->kind != Ast_BlockStmt || body->BlockStmt.stmts.count > 4) return false;
		callee = run_bytecode_lower(decl);
	}
	constexpr i32 instruction_limit = 32;
	if (callee->building || callee->requires_ast || callee->has_defer || callee->code.count > instruction_limit ||
	    callee->size > 512 || b->inlined_instructions + callee->code.count + callee->parameters.count > 128) return false;

	isize count = callee->code.count;
	i32 last_target = 0;
	for_array(k, callee->code) {
		RunBytecodeInstruction const &inst = callee->code[k];
		if (run_bytecode_inline_frame_operands(inst.op) < 0) return false;
		if (run_bytecode_has_branch_target(inst.op)) last_target = gb_max(last_target, inst.a);
		if (inst.op == RunBytecode_Return && k >= last_target) {
			count = k+1;
			break;
		}
	}
	for (RunBytecodeParameter param : callee->parameters) {
		if (param.index >= site->arguments.count || site->arguments[param.index] < 0) return false;
	}
	if (callee->code.count >= 2 && callee->result_size == 8) {
		RunBytecodeInstruction const &first = callee->code[0];
		RunBytecodeInstruction const &ret = callee->code[1];
		bool immediate = first.op >= RunBytecode_AddImm && first.op <= RunBytecode_AndNotImm;
		bool binary = first.op >= RunBytecode_Add && first.op <= RunBytecode_AndNot;
		if ((immediate || binary) && ret.op == RunBytecode_Return && ret.a == first.a) {
			i32 left = -1, right = -1;
			for (RunBytecodeParameter param : callee->parameters) {
				if (param.size != 8) continue;
				if (param.offset == first.b) left = site->arguments[param.index];
				if (param.offset == first.c) right = site->arguments[param.index];
			}
			if (left >= 0 && (immediate || right >= 0)) {
				run_bytecode_emit(b, first.op, site->result, left, immediate ? first.c : right);
				b->inlined_instructions += 1;
				return true;
			}
		}
	}

	i32 base = run_bytecode_slot(b->procedure, callee->size, callee->alignment);
	i32 start = cast(i32)b->procedure->lowering.count;
	for (RunBytecodeParameter param : callee->parameters) {
		run_bytecode_emit(b, RunBytecode_Copy, base+param.offset, site->arguments[param.index], param.size);
	}
	i32 targets[instruction_limit+1];
	i32 branches[instruction_limit];
	for (isize k = 0; k < count; k++) {
		RunBytecodeInstruction const &inst = callee->code[k];
		targets[k] = cast(i32)b->procedure->lowering.count;
		branches[k] = -1;
		if (inst.op == RunBytecode_Return) {
			if (callee->result_size > 0) run_bytecode_emit(b, RunBytecode_Copy, site->result, base+inst.a, callee->result_size);
			if (k+1 < count) branches[k] = run_bytecode_emit(b, RunBytecode_Jump);
			continue;
		}
		if (inst.op == RunBytecode_Constant) {
			run_bytecode_emit_constant(b, base+inst.a, callee->constants.data+inst.c, inst.b);
			continue;
		}
		i32 operands = run_bytecode_inline_frame_operands(inst.op);
		u64 value = 0;
		switch (inst.op) {
		case RunBytecode_Pointer: value = run_bytecode_inline_operand(inst); break;
		case RunBytecode_Offset: value = cast(u64)inst.c; break;
		case RunBytecode_Shl: case RunBytecode_Shr: case RunBytecode_Sar: case RunBytecode_MinMax: case RunBytecode_StringEqual:
		case RunBytecode_OverflowAdd: case RunBytecode_IntegerConvert:
			value = inst.flags;
			break;
		case RunBytecode_Deref: case RunBytecode_DerefOffset: case RunBytecode_DerefLoadPointer:
		case RunBytecode_DerefLoadOffset1: case RunBytecode_DerefLoadOffset2: case RunBytecode_DerefLoadOffset4: case RunBytecode_DerefLoadOffset8: case RunBytecode_DerefLoadOffset16:
		case RunBytecode_DerefStoreOffset1: case RunBytecode_DerefStoreOffset2: case RunBytecode_DerefStoreOffset4: case RunBytecode_DerefStoreOffset8: case RunBytecode_DerefStoreOffset16:
		case RunBytecode_DerefWidenU8: case RunBytecode_DerefWidenI8: case RunBytecode_DerefWidenU16: case RunBytecode_DerefWidenI16: case RunBytecode_DerefWidenU32: case RunBytecode_DerefWidenI32:
		case RunBytecode_Index: case RunBytecode_IndexLoad1: case RunBytecode_IndexLoad2: case RunBytecode_IndexLoad4: case RunBytecode_IndexLoad8:
		case RunBytecode_IndexWidenU8:
		case RunBytecode_QuoU: case RunBytecode_QuoI: case RunBytecode_ModU: case RunBytecode_ModI:
			value = callee->extras[inst.flags];
			break;
		default: break;
		}
		bool branch = run_bytecode_has_branch_target(inst.op);
		i32 instruction = run_bytecode_emit(b, inst.op, branch ? 0 : base+inst.a,
		                              inst.b + (operands >= 2 ? base : 0), inst.c + (operands >= 3 ? base : 0), value);
		if (branch) branches[k] = instruction;
	}
	i32 end = cast(i32)b->procedure->lowering.count;
	targets[count] = end;
	for (isize k = 0; k < count; k++) {
		if (branches[k] < 0) continue;
		RunBytecodeInstruction const &inst = callee->code[k];
		i32 target = inst.op == RunBytecode_Return ? end : targets[inst.a];
		b->procedure->lowering[branches[k]].a = target;
		if (target == end) b->last_join = end;
	}
	b->inlined_instructions += end-start;
	return true;
}

gb_internal bool run_bytecode_tokenizer_source_matches(Entity *entity, u64 expected) {
	if (entity == nullptr || entity->kind != Entity_Procedure || entity->decl_info == nullptr ||
	    entity->decl_info->attributes.count != 0) return false;
	Ast *literal = entity->decl_info->proc_lit;
	if (literal == nullptr || literal->kind != Ast_ProcLit || literal->ProcLit.body == nullptr || literal->ProcLit.body->kind != Ast_BlockStmt) return false;
	TokenPos close = literal->ProcLit.body->BlockStmt.close.pos;
	AstFile *file = thread_safe_get_ast_file_from_id(close.file_id);
	if (file == nullptr || close.file_id != entity->token.pos.file_id) return false;
	isize start = entity->token.pos.offset, end = close.offset+1;
	if (start < 0 || end <= start || end > file->tokenizer.end-file->tokenizer.start) return false;
	u8 const *source = file->tokenizer.start;
	u64 hash = 0xcbf29ce484222325ull;
	for (isize i = start; i < end; i++) {
		if (source[i] == '\r' && i+1 < end && source[i+1] == '\n') continue;
		hash = (hash ^ source[i])*0x100000001b3ull;
	}
	return hash == expected;
}

gb_internal i32 run_bytecode_inline_tokenizer(RunBytecodeLowering *b, RunBytecodeCall *site, Entity *entity) {
	if (entity == nullptr || entity->pkg == nullptr || entity->pkg->name != "odin_tokenizer" ||
	    build_context.overlay_file.len != 0 || build_context.int_size != 8) return -1;
	bool read = entity->token.string == "read_rune";
	if (!read && entity->token.string != "advance_rune") return -1;
	if (entity->pkg != try_get_core_package(&global_checker_ptr.load()->info, str_lit("odin/tokenizer"))) return -1;
	if (site->arguments.count != (read ? 2 : 1) || site->arguments[0] < 0) return -1;
	TypeProc *type = &base_type(site->type)->Proc;
	if (read && (site->arguments[1] < 0 || site->arguments[1] > UINT16_MAX ||
	             type_offset_of(type->results, 1, nullptr) != 8)) return -1;
	if (!run_bytecode_tokenizer_layout.checked) {
		run_bytecode_tokenizer_layout.checked = true;
		Scope *scope = entity->pkg->scope;
		Entity *read_rune = scope_lookup_current(scope, string_interner_insert(str_lit("read_rune")));
		Entity *advance_rune = scope_lookup_current(scope, string_interner_insert(str_lit("advance_rune")));
		// The guard skips only the ASCII path of these exact core implementations.
		if (!run_bytecode_tokenizer_source_matches(read_rune, 0x47680d837be0a9a4ull) ||
		    !run_bytecode_tokenizer_source_matches(advance_rune, 0xd270bca4692f987cull)) return -1;
		Type *tokenizer = base_type(type_deref(type->params->Tuple.variables[0]->type));
		char const *names[] = {"src", "ch", "offset", "read_offset", "line_offset", "line_count"};
		Type *types[] = {t_string, t_rune, t_int, t_int, t_int, t_int};
		for (isize i = 0; i < gb_count_of(names); i++) {
			Selection field = lookup_field(tokenizer, string_interner_insert(make_string_c(names[i])), false);
			if (field.entity == nullptr || field.index.count != 1 || !are_types_identical(field.entity->type, types[i])) return -1;
			run_bytecode_tokenizer_layout.offsets[i] = cast(i32)type_offset_of(tokenizer, field.index[0], nullptr);
		}
		run_bytecode_tokenizer_layout.size = cast(i32)run_size_of(tokenizer);
		run_bytecode_tokenizer_layout.valid = true;
	}
	if (!run_bytecode_tokenizer_layout.valid) return -1;
	return run_bytecode_emit(b, read ? RunBytecode_TokenizerReadAscii : RunBytecode_TokenizerAdvanceAscii,
	                   0, site->arguments[0], site->result, read ? site->arguments[1] : 0);
}

gb_internal RunBytecodeValue run_bytecode_call_expression(RunBytecodeLowering *b, Ast *node) {
	ast_node(ce, CallExpr, node);
	Type *wanted = run_type_of(node);
	TypeAndValue tv = type_and_value_of_expr(ce->proc);
	if (tv.mode == Addressing_Type) return run_bytecode_expression(b, ce->args[0], wanted);
	Entity *e = strip_entity_wrapping(entity_of_node(ce->proc));
	if (tv.mode == Addressing_Builtin && e != nullptr && ce->args.count > 0) {
		BuiltinProcId id = cast(BuiltinProcId)e->Builtin.id;
		Type *at = run_type_of(ce->args[0]);
		Type *bt = base_type(type_deref(at));
		if ((id == BuiltinProc_len || id == BuiltinProc_cap || id == BuiltinProc_raw_data) &&
		    (bt->kind == Type_Slice || bt->kind == Type_DynamicArray || bt->kind == Type_Array ||
		     (is_type_string(bt) && !is_type_cstring(bt) && !is_type_cstring16(bt)))) {
			i32 address = run_bytecode_address(b, ce->args[0]);
			if (is_type_pointer(at)) {
				i32 pointer = run_bytecode_slot(b->procedure, 8);
				run_bytecode_emit(b, RunBytecode_Load, pointer, address, 8);
				address = pointer;
			}
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			if (bt->kind == Type_Array) {
				if (id == BuiltinProc_raw_data) run_bytecode_emit(b, RunBytecode_Copy, dst, address, 8);
				else run_bytecode_emit(b, RunBytecode_Pointer, dst, 0, 0, cast(u64)bt->Array.count);
			} else {
				i32 offset = id == BuiltinProc_raw_data ? 0 : id == BuiltinProc_cap && bt->kind == Type_DynamicArray ? 16 : 8;
				address = run_bytecode_offset_address(b, address, address, offset);
				run_bytecode_load_address(b, dst, address, 8);
			}
			return {dst, wanted};
		}
		switch (id) {
		case BuiltinProc_mem_copy: case BuiltinProc_mem_copy_non_overlapping: {
			RunBytecodeValue to = run_bytecode_expression(b, ce->args[0], t_rawptr);
			RunBytecodeValue from = run_bytecode_expression(b, ce->args[1], t_rawptr);
			RunBytecodeValue count = run_bytecode_expression(b, ce->args[2], t_i64);
			run_bytecode_emit(b, RunBytecode_MemMove, to.offset, from.offset, count.offset);
			return {run_bytecode_slot(b->procedure, wanted), wanted};
		}
		case BuiltinProc_mem_zero: {
			RunBytecodeValue to = run_bytecode_expression(b, ce->args[0], t_rawptr);
			RunBytecodeValue count = run_bytecode_expression(b, ce->args[1], t_i64);
			run_bytecode_emit(b, RunBytecode_MemZero, to.offset, count.offset);
			return {run_bytecode_slot(b->procedure, wanted), wanted};
		}
		case BuiltinProc_unaligned_load: {
			RunBytecodeValue pointer = run_bytecode_expression(b, ce->args[0]);
			i32 address = run_bytecode_slot(b->procedure, 8);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			run_bytecode_emit(b, RunBytecode_Deref, address, pointer.offset, 0, cast(u64)node);
			run_bytecode_load_address(b, dst, address, cast(i32)run_size_of(wanted));
			return {dst, wanted};
		}
		case BuiltinProc_overflow_add: {
			Type *tuple = base_type(wanted);
			Type *value_type = tuple->Tuple.variables[0]->type;
			i64 status = type_offset_of(tuple, 1, nullptr);
			if (!run_bytecode_plain_integer(value_type) || status >= 256 ||
			    run_size_of(tuple->Tuple.variables[1]->type) != 1) break;
			RunBytecodeValue x = run_bytecode_expression(b, ce->args[0], value_type);
			RunBytecodeValue y = run_bytecode_expression(b, ce->args[1], value_type);
			i32 right = run_bytecode_widen(b, y, true);
			i32 left = run_bytecode_widen(b, x);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			u64 format = (cast(u64)status << 8) | cast(u64)(run_size_of(value_type)*8) |
			             (run_is_signed(value_type) ? 128 : 0);
			run_bytecode_emit(b, RunBytecode_OverflowAdd, dst, left, right, format);
			return {dst, wanted};
		}
		case BuiltinProc_min: case BuiltinProc_max: {
			if (ce->args.count != 2 || !run_bytecode_plain_integer(wanted)) break;
			RunBytecodeValue x = run_bytecode_expression(b, ce->args[0], wanted);
			RunBytecodeValue y = run_bytecode_expression(b, ce->args[1], wanted);
			i32 right = run_bytecode_widen(b, y, true);
			i32 left = run_bytecode_widen(b, x);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			u64 format = (id == BuiltinProc_max ? 1 : 0) | (run_is_signed(wanted) ? 2 : 0);
			run_bytecode_emit(b, RunBytecode_MinMax, dst, left, right, format);
			return {dst, wanted};
		}
		case BuiltinProc_simd_lanes_eq: {
			if (!run_bytecode_byte_vector16(at) || !run_bytecode_byte_vector16(wanted)) break;
			RunBytecodeValue x = run_bytecode_expression(b, ce->args[0], at);
			RunBytecodeValue y = run_bytecode_expression(b, ce->args[1], at);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			run_bytecode_emit(b, RunBytecode_SimdEqByte16, dst, x.offset, y.offset);
			return {dst, wanted};
		}
		case BuiltinProc_simd_reduce_or: case BuiltinProc_simd_reduce_min: {
			if (!run_bytecode_byte_vector16(at) || base_type(wanted) != t_u8) break;
			RunBytecodeValue x = run_bytecode_expression(b, ce->args[0], at);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			run_bytecode_emit(b, id == BuiltinProc_simd_reduce_or ? RunBytecode_SimdOrByte16 : RunBytecode_SimdMinByte16, dst, x.offset);
			return {dst, wanted};
		}
		case BuiltinProc_simd_select: {
			if (!run_bytecode_byte_vector16(at) || !run_bytecode_byte_vector16(wanted)) break;
			RunBytecodeValue cond = run_bytecode_expression(b, ce->args[0], at);
			RunBytecodeValue yes = run_bytecode_expression(b, ce->args[1], wanted);
			RunBytecodeValue no = run_bytecode_expression(b, ce->args[2], wanted);
			i32 dst = run_bytecode_slot(b->procedure, wanted);
			run_bytecode_emit(b, RunBytecode_SimdSelectByte16, dst, cond.offset, yes.offset, cast(u64)no.offset);
			return {dst, wanted};
		}
		default:
			break;
		}
	}
	Type *type = ce->proc->tav.type;
	if (e != nullptr && e->kind == Entity_Procedure && (!is_type_proc(type) ||
	    (!base_type(type)->Proc.is_poly_specialized && !are_types_identical(type, e->type)))) type = e->type;
	bool direct = e != nullptr && e->kind == Entity_Procedure && !(e->flags & EntityFlag_Disabled);
	Entity *deferred = nullptr;
	bool defer_at_runtime = false;
	if (direct && entity_has_deferred_procedure(e)) {
		b->procedure->has_defer = true;
		DeferredProcedure const &d = e->Procedure.deferred_procedure;
		Type *params = base_type(type)->Proc.params;
		Type *deferred_params = base_type(d.entity->type)->Proc.params;
		if (node != b->standalone_call || d.kind != DeferredProcedure_in || !are_types_identical(params, deferred_params) ||
		    e->Procedure.is_foreign || d.entity->Procedure.is_foreign || d.entity->decl_info == nullptr) {
			defer_at_runtime = true;
		} else {
			deferred = d.entity;
		}
	}
	bool indirect = e == nullptr || e->kind != Entity_Procedure;
	if ((direct || indirect) && ce->split_args != nullptr && is_type_proc(type) && !base_type(type)->Proc.c_vararg) {
		TypeProc *pt = &base_type(type)->Proc;
		RunBytecodeCall arguments = {};
		RunBytecodeCall *site = &arguments;
		site->node = node;
		site->type = type;
		site->deferred_entity = defer_at_runtime ? e : nullptr;
		site->callee_offset = -1;
		if (indirect) {
			site->callee_offset = run_bytecode_expression(b, ce->proc).offset;
		} else if (e->Procedure.is_foreign) {
			site->foreign = e;
		} else if (e->decl_info != nullptr) {
			site->callee = run_procedure_value(e->decl_info);
			site->decl = e->decl_info;
		} else {
			b->procedure->requires_ast = true;
			return {-1, wanted};
		}
		isize count = pt->params != nullptr ? pt->params->Tuple.variables.count : 0;
		site->arguments = array_make<i32>(b->scratch, count);
		for (isize i = 0; i < count; i++) site->arguments[i] = -1;
		Array<RunBytecodeValue> values = array_make<RunBytecodeValue>(b->scratch);
		defer (array_free(&values));
		i32 first_argument = cast(i32)b->procedure->lowering.count;
		for (Ast *arg : ce->split_args->positional) {
			isize index = values.count;
			if (pt->variadic) index = gb_min(index, cast(isize)pt->variadic_index);
			Entity *param = count > 0 ? pt->params->Tuple.variables[gb_min(index, count-1)] : nullptr;
			if (param != nullptr && param->kind != Entity_Variable) { array_add(&values, RunBytecodeValue{-1, nullptr}); continue; }
			RunBytecodeValue value = run_bytecode_expression(b, arg);
			if (value.type != nullptr && is_type_tuple(value.type)) {
				for_array(i, value.type->Tuple.variables) array_add(&values, RunBytecodeValue{value.offset + cast(i32)type_offset_of(value.type, i, nullptr), value.type->Tuple.variables[i]->type});
			} else array_add(&values, value);
		}
		bool expand = ce->ellipsis.pos.line != 0;
		for (isize i = 0; i < count; i++) {
			Entity *param = pt->params->Tuple.variables[i];
			if (param->kind != Entity_Variable) continue;
			if (pt->variadic && i == pt->variadic_index && !expand) {
				if (values.count <= i) break;
				Type *elem = base_type(param->type)->Slice.elem;
				isize n = values.count-i;
				i32 data = run_bytecode_slot(b->procedure, n*run_size_of(elem), run_align_of(elem));
				for (isize j = 0; j < n; j++) {
					RunBytecodeValue v = run_bytecode_convert(b, values[i+j], elem, node);
					run_bytecode_emit(b, RunBytecode_Copy, data + cast(i32)(j*run_size_of(elem)), v.offset, cast(i32)run_size_of(elem));
				}
				i32 slice = run_bytecode_slot(b->procedure, param->type);
				run_bytecode_emit(b, RunBytecode_Address, slice, data);
				run_bytecode_emit(b, RunBytecode_Pointer, slice+8, 0, 0, cast(u64)n);
				site->arguments[i] = slice;
			} else if (i < values.count && values[i].type != nullptr) {
				site->arguments[i] = run_bytecode_convert(b, values[i], param->type, node).offset;
			}
			if (pt->variadic && i == pt->variadic_index) break;
		}
		for (Ast *arg : ce->split_args->named) {
			ast_node(fv, FieldValue, arg);
			isize index = lookup_procedure_parameter(pt, fv->field->Ident.token.string);
			if (index >= 0 && pt->params->Tuple.variables[index]->kind == Entity_Variable) site->arguments[index] = run_bytecode_expression(b, fv->value, pt->params->Tuple.variables[index]->type).offset;
		}
		i32 assertion_passed = -1;
		if (direct && site->decl != nullptr && !e->Procedure.is_foreign && e->pkg != nullptr &&
		    e->pkg->kind == Package_Runtime &&
		    build_context.overlay_file.len == 0 && !defer_at_runtime && deferred == nullptr &&
		    (e->token.string == "assert" || e->token.string == "assert_contextless") &&
		    count == 3 && site->arguments[0] >= 0 && pt->params->Tuple.variables[0]->type == t_bool &&
		    pt->params->Tuple.variables[1]->Variable.param_value.kind == ParameterValue_Expression &&
		    pt->params->Tuple.variables[2]->Variable.param_value.kind == ParameterValue_Location) {
			assertion_passed = run_bytecode_branch_condition(b, {site->arguments[0], t_bool}, true);
			site->arguments[0] = run_bytecode_slot(b->procedure, t_bool);
			run_bytecode_emit(b, RunBytecode_Pointer, site->arguments[0]);
		}
		for (isize i = 0; i < count; i++) {
			Entity *param = pt->params->Tuple.variables[i];
			if (param->kind != Entity_Variable || site->arguments[i] >= 0) continue;
			i32 dst = run_bytecode_slot(b->procedure, param->type);
			site->arguments[i] = dst;
			ParameterValueKind kind = param->Variable.param_value.kind;
			if (kind == ParameterValue_Value) {
				RunBytecodeValue v = run_bytecode_expression(b, param->Variable.param_value.ast_value, param->type);
				run_bytecode_copy_value(b, dst, v, cast(i32)run_size_of(param->type), true);
			} else {
				i32 size = cast(i32)run_size_of(param->type);
				alignas(16) u8 inline_bytes[32] = {};
				u8 *data = size <= 32 && run_align_of(param->type) <= 16 ? inline_bytes :
				           cast(u8 *)gb_alloc_align(b->scratch, size, run_align_of(param->type));
				if (data != inline_bytes) memset(data, 0, size);
				RunFrame f = {}; f.entity = b->procedure->decl->entity.load();
				run_current_lane.permanent += 1;
				run_default_argument(&f, param, pt, node, data);
				run_current_lane.permanent -= 1;
				run_bytecode_emit_constant(b, dst, data, size);
				if (data != inline_bytes) gb_free(b->scratch, data);
			}
		}
		site->result = run_bytecode_slot(b->procedure, pt->results);
		i32 tokenizer_ascii = -1;
		if (!indirect && site->decl != nullptr && deferred == nullptr && !defer_at_runtime && !pt->variadic) {
			run_bytecode_borrow_call_arguments(b, site, pt, first_argument);
			if (run_bytecode_inline_leaf_call(b, site)) return {site->result, wanted};
			tokenizer_ascii = run_bytecode_inline_tokenizer(b, site, e);
		}
		if (site->borrowed_arguments) {
			RunBytecodeProcedure layout = {};
			for (Entity *param : pt->params->Tuple.variables) run_bytecode_slot(&layout, param->type);
			site->snapshot = run_bytecode_slot(b->procedure, layout.size, layout.alignment);
		}
		site->pointers = run_bytecode_slot(b->procedure, gb_max(count, cast(isize)1)*8);
		site = gb_alloc_item(b->permanent, RunBytecodeCall);
		*site = arguments;
		site->arguments = array_clone(b->permanent, arguments.arguments);
		if (indirect) {
			site->owner_indirect = gb_alloc_item(b->permanent, RunBytecodeCall);
			*site->owner_indirect = *site;
		}
		run_bytecode_emit(b, RunBytecode_Call, 0, 0, 0, cast(u64)site);
		if (tokenizer_ascii >= 0) run_bytecode_patch(b, tokenizer_ascii);
		if (defer_at_runtime) run_bytecode_emit(b, RunBytecode_DeferCall, 0, 0, 0, cast(u64)site);
		if (deferred != nullptr) {
			RunBytecodeCall *cleanup = gb_alloc_item(b->permanent, RunBytecodeCall);
			*cleanup = *site;
			cleanup->callee = run_procedure_of_entity(deferred, node);
			cleanup->type = deferred->type;
			cleanup->decl = deferred->decl_info;
			cleanup->result = run_bytecode_slot(b->procedure, base_type(deferred->type)->Proc.results);
			i32 count_slot = run_bytecode_slot(b->procedure, 8);
			run_bytecode_emit(b, RunBytecode_DeferCount, count_slot);
			array_add(&b->defers, RunBytecodeDefer{nullptr, cleanup, count_slot});
		}
		if (assertion_passed >= 0) run_bytecode_patch(b, assertion_passed);
		return {site->result, wanted};
	}
	i32 dst = run_bytecode_slot(b->procedure, wanted);
	if (wanted != nullptr) run_bytecode_emit(b, RunBytecode_Zero, dst, cast(i32)run_size_of(wanted));
	run_bytecode_emit(b, RunBytecode_EvaluateExpression, dst, 0, 0, cast(u64)node);
	return {dst, wanted};
}

gb_internal RunBytecodeValue run_bytecode_optional(RunBytecodeLowering *b, Ast *node, Ast *operand, Ast *otherwise, TokenKind branch, Ast *label) {
	RunBytecodeProcedure *p = b->procedure;
	RunBytecodeValue value = run_bytecode_expression(b, operand);
	if (p->requires_ast) return {-1, run_type_of(node)};
	RunBytecodeValue status = value;
	RunBytecodeValue result = {-1, run_type_of(node)};
	if (is_type_tuple(value.type)) {
		isize last = value.type->Tuple.variables.count-1;
		status = {value.offset + cast(i32)type_offset_of(value.type, last, nullptr), value.type->Tuple.variables[last]->type};
		if (last > 0 && result.type != nullptr) {
			result = {value.offset, last == 1 ? value.type->Tuple.variables[0]->type : result.type};
		}
	}
	i32 ok;
	if (is_type_boolean(status.type)) {
		ok = run_bytecode_widen(b, status);
	} else {
		ok = run_bytecode_slot(p, 8);
		run_bytecode_emit(b, RunBytecode_IsNil, ok, status.offset, 0, cast(u64)status.type);
	}
	i32 success = run_bytecode_emit(b, RunBytecode_If, 0, ok);
	if (otherwise != nullptr) {
		Type *type = run_type_of(node);
		i32 dst = run_bytecode_slot(p, type);
		RunBytecodeValue alternate = run_bytecode_expression(b, otherwise, type);
		i32 size = cast(i32)run_size_of(type);
		run_bytecode_emit(b, RunBytecode_Copy, dst, alternate.offset, size);
		i32 done = run_bytecode_emit(b, RunBytecode_Jump);
		run_bytecode_patch(b, success);
		result = run_bytecode_convert(b, result, type, node);
		run_bytecode_emit(b, RunBytecode_Copy, dst, result.offset, size);
		run_bytecode_patch(b, done);
		return {dst, type};
	}
	if (branch == Token_or_return) {
		Type *results = p->type->results;
		isize last = results->Tuple.variables.count-1;
		Entity *e = results->Tuple.variables[last];
		RunBytecodeValue returned = run_bytecode_convert(b, status, e->type, node);
		run_bytecode_emit(b, RunBytecode_Copy, p->result + cast(i32)type_offset_of(results, last, nullptr), returned.offset, cast(i32)run_size_of(e->type));
		run_bytecode_return(b);
	} else {
		run_bytecode_branch(b, branch == Token_or_break ? Token_break : Token_continue, label);
	}
	run_bytecode_patch(b, success);
	return run_bytecode_convert(b, result, run_type_of(node), node);
}

gb_internal bool run_bytecode_compound(RunBytecodeLowering *b, Ast *node, Type *type, i32 dst) {
	ast_node(literal, CompoundLit, node);
	Type *base = base_type(type);
	struct Initializer {
		Ast *expr;
		Type *type;
		i32 offset;
	};
	Initializer inline_fields[12];
	Array<Initializer> fields = {b->scratch, inline_fields, 0, gb_count_of(inline_fields)};
	bool allocated = literal->elems.count > gb_count_of(inline_fields);
	if (allocated) fields = array_make<Initializer>(b->scratch, 0, literal->elems.count);
	defer (if (allocated) array_free(&fields));
	if (base->kind == Type_Struct && !run_is_soa(base)) {
		type_set_offsets(base);
		for_array(i, literal->elems) {
			Ast *expr = literal->elems[i];
			if (expr->kind == Ast_FieldValue) {
				ast_node(field, FieldValue, expr);
				if (field->field->kind != Ast_Ident) return false;
				Selection sel = run_lookup_field(field->field, type, field->field->Ident.interned);
				if (sel.entity == nullptr || sel.indirect || sel.is_bit_field) return false;
				array_add(&fields, Initializer{field->value, sel.entity->type,
				                              cast(i32)type_offset_of_from_selection(type, sel)});
			} else {
				if (i >= base->Struct.fields.count) return false;
				i32 offset = base->Struct.is_raw_union ? 0 : cast(i32)base->Struct.offsets[i];
				array_add(&fields, Initializer{expr, base->Struct.fields[i]->type, offset});
			}
		}
	} else if (base->kind == Type_Array || base->kind == Type_SimdVector) {
		Type *elem = base->kind == Type_Array ? base->Array.elem : base->SimdVector.elem;
		i64 stride = run_size_of(elem);
		for_array(i, literal->elems) {
			Ast *expr = literal->elems[i];
			if (expr->kind == Ast_FieldValue) return false;
			array_add(&fields, Initializer{expr, elem, cast(i32)(i*stride)});
		}
	} else {
		return false;
	}
	run_bytecode_emit(b, RunBytecode_Zero, dst, cast(i32)run_size_of(type));
	for (Initializer const &field : fields) {
		RunBytecodeValue value = run_bytecode_read_now(b, field.expr, field.type);
		run_bytecode_copy_value(b, dst+field.offset, value, cast(i32)run_size_of(field.type));
	}
	return true;
}

gb_internal RunBytecodeValue run_bytecode_expression(RunBytecodeLowering *b, Ast *node, Type *wanted) {
	u16 previous = b->flags;
	b->flags = run_state_flags(b->flags, node->state_flags);
	defer (b->flags = previous);
	Type *type = run_type_of(node);
	if (type != nullptr && (is_type_untyped_nil(type) || is_type_untyped_uninit(type))) {
		if (wanted == nullptr) return {-1, type};
		i32 offset = run_bytecode_slot(b->procedure, wanted);
		run_bytecode_emit(b, RunBytecode_Zero, offset, cast(i32)run_size_of(wanted));
		return {offset, wanted};
	}
	if (node->tav.value().kind != ExactValue_Invalid || node->tav.mode == Addressing_Type) {
		return run_bytecode_constant(b, node, wanted != nullptr ? wanted : type);
	}
	RunBytecodeValue value = {-1, type};
	switch (node->kind) {
	case Ast_CompoundLit:
		value.offset = run_bytecode_slot(b->procedure, type);
		if (!run_bytecode_compound(b, node, type, value.offset)) {
			run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)run_size_of(type));
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
		}
		break;
	case Ast_ParenExpr: return run_bytecode_expression(b, node->ParenExpr.expr, wanted);
	case Ast_Ident: case Ast_SelectorExpr: case Ast_DerefExpr: case Ast_IndexExpr: case Ast_Implicit: {
		Entity *e = strip_entity_wrapping(entity_of_node(node));
		value.offset = run_bytecode_slot(b->procedure, type);
		if (e != nullptr && e->kind == Entity_Procedure) {
			run_bytecode_emit(b, RunBytecode_Pointer, value.offset, 0, 0, cast(u64)run_procedure_of_entity(e, node));
		} else if (node->kind == Ast_IndexExpr && is_type_tuple(type)) {
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
		} else if (node->kind == Ast_SelectorExpr && node->SelectorExpr.swizzle_count > 0) {
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
		} else if (e != nullptr && e->kind == Entity_Nil) {
			run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)run_size_of(type));
		} else if (node->kind == Ast_Ident && e != nullptr && e->kind == Entity_Variable && !(e->flags & EntityFlag_Using)) {
			RunBytecodeProcedure *p = b->procedure;
			if (i32 *index = map_get(&p->local_indices, e)) {
				RunBytecodeBinding const &binding = p->locals[*index];
				run_bytecode_emit(b, binding.indirect ? RunBytecode_Load : RunBytecode_Copy, value.offset, binding.offset, cast(i32)run_size_of(type));
			} else {
				i32 address = run_bytecode_address(b, node);
				run_bytecode_load_address(b, value.offset, address, cast(i32)run_size_of(type));
			}
		} else {
			i32 address = run_bytecode_address(b, node);
			run_bytecode_load_address(b, value.offset, address, cast(i32)run_size_of(type));
		}
		break;
	}
	case Ast_BinaryExpr: {
		ast_node(be, BinaryExpr, node);
		TokenKind token = be->op.kind;
		if (token == Token_CmpAnd || token == Token_CmpOr) {
			value.offset = run_bytecode_slot(b->procedure, type);
			RunBytecodeValue x = run_bytecode_expression(b, be->left, type);
			run_bytecode_emit(b, RunBytecode_Copy, value.offset, x.offset, cast(i32)run_size_of(type));
			i32 jump = run_bytecode_branch_value(b, token == Token_CmpOr, x);
			RunBytecodeValue y = run_bytecode_expression(b, be->right, type);
			run_bytecode_emit(b, RunBytecode_Copy, value.offset, y.offset, cast(i32)run_size_of(type));
			run_bytecode_patch(b, jump);
		} else if (token == Token_in || token == Token_not_in) {
			value.offset = run_bytecode_slot(b->procedure, type);
			Type *set = base_type(run_type_of(be->right));
			Type *element = run_type_of(be->left);
			if (set->kind == Type_BitSet && run_bytecode_plain_integer(element) && run_size_of(set) <= 16 &&
			    set->BitSet.lower >= -(1ll<<55) && set->BitSet.lower < (1ll<<55)) {
				i32 bit = run_bytecode_widen(b, run_bytecode_expression(b, be->left));
				RunBytecodeValue bits = run_bytecode_expression(b, be->right);
				u64 width = cast(u64)run_size_of(set)*8;
				if (set->BitSet.lower == 0 && token == Token_in) {
					run_bytecode_emit(b, RunBytecode_BitInZero, value.offset, bit, bits.offset, width);
				} else {
					u64 format = (cast(u64)set->BitSet.lower << 8) | width;
					run_bytecode_emit(b, token == Token_in ? RunBytecode_BitIn : RunBytecode_BitNotIn, value.offset, bit, bits.offset, format);
				}
			} else {
				run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
			}
		} else {
			bool compare = token == Token_CmpEq || token == Token_NotEq || token == Token_Lt || token == Token_LtEq || token == Token_Gt || token == Token_GtEq;
			Type *operand = compare ? run_type_of(be->left) : type;
			Type *right_type = run_type_of(be->right);
			if (operand == nullptr || is_type_untyped_nil(operand)) operand = right_type;
			bool left_nil = is_type_untyped_nil(run_type_of(be->left));
			if (compare && (left_nil || is_type_untyped_nil(right_type))) {
				value.offset = run_bytecode_slot(b->procedure, type);
				Type *bt = base_type(operand);
				bool pointer_nil = is_type_pointer(bt) || is_type_multi_pointer(bt) || is_type_rawptr(bt) ||
				                   is_type_proc(bt) || is_type_cstring(bt) || is_type_cstring16(bt) ||
				                   bt->kind == Type_Slice || bt->kind == Type_DynamicArray || bt->kind == Type_Map;
				if (pointer_nil) {
					RunBytecodeValue other = run_bytecode_expression(b, left_nil ? be->right : be->left);
					run_bytecode_emit(b, token == Token_CmpEq ? RunBytecode_EqImm : RunBytecode_NeImm, value.offset, other.offset, 0);
				} else {
					run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
				}
			} else {
				Type *required_right = token == Token_Shl || token == Token_Shr ? right_type : operand;
				RunBytecodeValue y = run_bytecode_find_local_operand(b, be->right, required_right);
				bool right_can_write = y.offset < 0 && be->right->tav.value().kind == ExactValue_Invalid;
				RunBytecodeValue x = right_can_write ? run_bytecode_expression(b, be->left, operand) : run_bytecode_read_now(b, be->left, operand);
				if (y.offset < 0) y = run_bytecode_expression(b, be->right, required_right);
				value = run_bytecode_binary(b, token, operand, x, y, node, compare, true, -1, true);
			}
		}
		break;
	}
	case Ast_UnaryExpr: {
		ast_node(ue, UnaryExpr, node);
		if (ue->op.kind == Token_And && !is_type_tuple(type)) {
			value.offset = run_bytecode_address(b, ue->expr, true);
		} else if (ue->op.kind == Token_Add) {
			value = run_bytecode_expression(b, ue->expr, type);
		} else if (run_bytecode_plain_integer(type) && ue->op.kind == Token_Not) {
			RunBytecodeValue x = run_bytecode_expression(b, ue->expr);
			value.offset = run_bytecode_slot(b->procedure, type);
			run_bytecode_emit(b, RunBytecode_Not, value.offset, run_bytecode_widen(b, x));
		} else if (run_bytecode_plain_integer(type) && (ue->op.kind == Token_Sub || ue->op.kind == Token_Xor)) {
			RunBytecodeValue x = run_bytecode_expression(b, ue->expr, type);
			i32 zero = run_bytecode_slot(b->procedure, type);
			run_bytecode_emit(b, RunBytecode_Pointer, zero, 0, 0, ue->op.kind == Token_Xor ? ~0ull : 0);
			value = run_bytecode_binary(b, ue->op.kind, type, RunBytecodeValue{zero, type}, x, node, false);
		} else {
			value.offset = run_bytecode_slot(b->procedure, type);
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
		}
		break;
	}
	case Ast_CallExpr: value = run_bytecode_call_expression(b, node); break;
	case Ast_SliceExpr: {
		ast_node(se, SliceExpr, node);
		Type *source = run_type_of(se->expr);
		Type *bt = base_type(type_deref(source));
		Type *element = nullptr;
		RunBytecodeSlice slice = {node, -1, 0, -1, -1, true, false, !build_context.no_bounds_check && (b->flags & StateFlag_no_bounds_check) == 0};
		switch (bt->kind) {
		case Type_Array:
			element = bt->Array.elem;
			slice.count = bt->Array.count;
			slice.indirect = false;
			break;
		case Type_Slice: element = bt->Slice.elem; break;
		case Type_DynamicArray: element = bt->DynamicArray.elem; break;
		case Type_MultiPointer: element = bt->MultiPointer.elem; slice.multi_pointer = true; break;
		case Type_Basic:
			if (bt == t_string || bt == t_string16) element = bt == t_string16 ? t_u16 : t_u8;
			break;
		}
		value.offset = run_bytecode_slot(b->procedure, type);
		if (element == nullptr) {
			run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)run_size_of(type));
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
			break;
		}
		i32 address = run_bytecode_address(b, se->expr);
		if (is_type_pointer(source)) {
			run_bytecode_emit(b, RunBytecode_Load, address, address, 8);
			run_bytecode_emit(b, RunBytecode_Deref, address, address, 0, cast(u64)node);
		}
		if (se->low != nullptr) slice.low = run_bytecode_expression(b, se->low, t_i64).offset;
		if (se->high != nullptr) slice.high = run_bytecode_expression(b, se->high, t_i64).offset;
		slice.size = run_size_of(element);
		RunBytecodeSlice *info = gb_alloc_item(b->permanent, RunBytecodeSlice);
		*info = slice;
		run_bytecode_emit(b, RunBytecode_Slice, value.offset, address, 0, cast(u64)info);
		break;
	}
	case Ast_TypeCast:
		if (node->TypeCast.token.kind == Token_transmute) {
			RunBytecodeValue from = run_bytecode_expression(b, node->TypeCast.expr);
			value.offset = run_bytecode_slot(b->procedure, type);
			run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)run_size_of(type));
			run_bytecode_emit(b, RunBytecode_Copy, value.offset, from.offset, cast(i32)gb_min(run_size_of(type), run_size_of(from.type)));
		} else value = run_bytecode_expression(b, node->TypeCast.expr, type);
		break;
	case Ast_AutoCast: value = run_bytecode_expression(b, node->AutoCast.expr, type); break;
	case Ast_SelectorCallExpr: value = run_bytecode_expression(b, node->SelectorCallExpr.call, type); break;
	case Ast_TypeAssertion: {
		Ast *operand = node->TypeAssertion.expr;
		Type *from = base_type(run_type_of(operand));
		if (from->kind != Type_Union && !is_type_any(from)) {
			value.offset = run_bytecode_slot(b->procedure, type);
			run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)run_size_of(type));
			run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
			break;
		}
		bool with_ok = is_type_tuple(type);
		Type *target = with_ok ? type->Tuple.variables[0]->type : type;
		RunBytecodeTypeAssertion *info = gb_alloc_item(b->permanent, RunBytecodeTypeAssertion);
		*info = {};
		info->node = node;
		info->value_size = cast(i32)run_size_of(target);
		if (with_ok) {
			info->ok_offset = cast(i32)type_offset_of(type, 1, nullptr);
			info->ok_size = cast(i32)run_size_of(type->Tuple.variables[1]->type);
		}
		if (is_type_any(from)) {
			info->any = true;
			info->tag = run_typeid(target);
		} else if (is_type_union_maybe_pointer(from)) {
			if (are_types_identical(from->Union.variants[0], target)) info->tag_size = -1;
		} else {
			run_size_of(from);
			Type *match_target = target;
			if (Type *vt = type_info_variant_shim_type(from, target)) {
				match_target = vt;
				info->deref_shim = true;
			}
			for_array(i, from->Union.variants) {
				if (!are_types_identical(from->Union.variants[i], match_target)) continue;
				info->tag_size = cast(i32)union_tag_size(from);
				if (info->tag_size != 0) info->tag_offset = cast(i32)align_formula(from->Union.variant_block_size, info->tag_size);
				info->tag = i + (from->Union.kind != UnionType_no_nil);
				break;
			}
		}
		value.offset = run_bytecode_slot(b->procedure, type);
		i32 address = run_bytecode_address(b, operand);
		run_bytecode_emit(b, RunBytecode_TypeAssertion, value.offset, address, 0, cast(u64)info);
		break;
	}
	case Ast_TernaryWhenExpr: {
		ast_node(te, TernaryWhenExpr, node);
		value = run_bytecode_expression(b, te->cond->tav.value().value_bool ? te->x : te->y, type);
		break;
	}
	case Ast_TernaryIfExpr: {
		ast_node(te, TernaryIfExpr, node);
		value.offset = run_bytecode_slot(b->procedure, type);
		RunBytecodeValue cond = run_bytecode_read_now(b, te->cond);
		i32 otherwise = run_bytecode_branch_condition(b, cond);
		RunBytecodeValue x = run_bytecode_expression(b, te->x, type);
		run_bytecode_emit(b, RunBytecode_Copy, value.offset, x.offset, cast(i32)run_size_of(type));
		i32 done = run_bytecode_emit(b, RunBytecode_Jump);
		run_bytecode_patch(b, otherwise);
		RunBytecodeValue y = run_bytecode_expression(b, te->y, type);
		run_bytecode_emit(b, RunBytecode_Copy, value.offset, y.offset, cast(i32)run_size_of(type));
		run_bytecode_patch(b, done);
		break;
	}
	case Ast_OrElseExpr:
		value = run_bytecode_optional(b, node, node->OrElseExpr.x, node->OrElseExpr.y, Token_Invalid, nullptr);
		break;
	case Ast_OrReturnExpr:
		value = run_bytecode_optional(b, node, node->OrReturnExpr.expr, nullptr, Token_or_return, nullptr);
		break;
	case Ast_OrBranchExpr:
		value = run_bytecode_optional(b, node, node->OrBranchExpr.expr, nullptr, node->OrBranchExpr.token.kind, node->OrBranchExpr.label);
		break;
	default:
		value.offset = run_bytecode_slot(b->procedure, type);
		run_bytecode_emit(b, RunBytecode_Zero, value.offset, cast(i32)(type != nullptr ? run_size_of(type) : 8));
		run_bytecode_emit(b, RunBytecode_EvaluateExpression, value.offset, 0, 0, cast(u64)node);
		break;
	}
	value.type = type;
	return wanted != nullptr ? run_bytecode_convert(b, value, wanted, node, true) : value;
}

gb_internal void run_bytecode_cleanup(RunBytecodeLowering *b, isize defer_count, isize scope_count) {
	isize end = b->defers.count;
	for (isize i = b->scopes.count; i > scope_count; i--) {
		RunBytecodeScopeEntry scope = b->scopes[i-1];
		for (isize j = end; j > gb_max(scope.defers, defer_count); j--) {
			RunBytecodeDefer d = b->defers[j-1];
			run_bytecode_emit(b, RunBytecode_DrainDefers, d.deferred_calls);
			if (d.call != nullptr) run_bytecode_emit(b, RunBytecode_Call, 0, 0, 0, cast(u64)d.call);
			else run_bytecode_statement(b, d.statement);
		}
		end = gb_max(scope.defers, defer_count);
		RunLoweredInstruction const &enter = b->procedure->lowering[scope.instruction];
		run_bytecode_emit(b, RunBytecode_Unscope, enter.a, enter.b, scope.instruction);
	}
	for (isize i = end; i > defer_count; i--) {
		RunBytecodeDefer d = b->defers[i-1];
		run_bytecode_emit(b, RunBytecode_DrainDefers, d.deferred_calls);
		if (d.call != nullptr) run_bytecode_emit(b, RunBytecode_Call, 0, 0, 0, cast(u64)d.call);
		else run_bytecode_statement(b, d.statement);
	}
}
gb_internal void run_bytecode_return(RunBytecodeLowering *b) {
	RunBytecodeProcedure *p = b->procedure;
	i32 result = p->result;
	if (p->type->has_named_results && (b->defers.count > 0 || b->may_defer)) {
		if (p->return_snapshot < 0) p->return_snapshot = run_bytecode_slot(p, p->type->results);
		result = p->return_snapshot;
		run_bytecode_emit(b, RunBytecode_Copy, result, p->result, p->result_size);
	}
	run_bytecode_cleanup(b, 0, 0);
	run_bytecode_emit(b, RunBytecode_Return, result);
}

gb_internal void run_bytecode_branch(RunBytecodeLowering *b, TokenKind token, Ast *label_node) {
	Entity *label = label_node != nullptr ? entity_of_node(label_node) : nullptr;
	for (isize i = b->branches.count; i > 0; i--) {
		RunBytecodeBranch *branch = b->branches[i-1];
		if (label != nullptr ? branch->label != label : branch->label_only) continue;
		if (token == Token_continue && !branch->loop) continue;
		if (token == Token_fallthrough && branch->loop) continue;
		run_bytecode_cleanup(b, token == Token_continue ? branch->continue_depth : branch->break_depth, branch->scope_depth);
		i32 jump = run_bytecode_emit(b, RunBytecode_Jump);
		if (token == Token_continue) array_add(&branch->continues, jump);
		else if (token == Token_fallthrough) array_add(&branch->falls, jump);
		else array_add(&branch->breaks, jump);
		return;
	}
	b->procedure->requires_ast = true;
}

gb_internal void run_bytecode_begin_label(RunBytecodeLowering *b, RunBytecodeBranch *branch, Ast *label) {
	branch->label = run_label_of(label);
	branch->label_only = true;
	branch->break_depth = cast(i32)b->defers.count;
	branch->scope_depth = cast(i32)b->scopes.count;
	branch->breaks.allocator = b->scratch;
	array_add(&b->branches, branch);
}

gb_internal void run_bytecode_end_label(RunBytecodeLowering *b, RunBytecodeBranch *branch) {
	for (i32 patch : branch->breaks) run_bytecode_patch(b, patch);
	b->branches.count -= 1;
	array_free(&branch->breaks);
}

gb_internal void run_bytecode_begin_scope(RunBytecodeLowering *b, bool restore_context) {
	i32 slot = run_bytecode_slot(b->procedure, sizeof(RunBytecodeScope));
	i32 instruction = run_bytecode_emit(b, RunBytecode_Scope, slot, restore_context);
	array_add(&b->scopes, RunBytecodeScopeEntry{instruction, b->defers.count});
}

gb_internal void run_bytecode_end_scope(RunBytecodeLowering *b) {
	isize index = b->scopes.count-1;
	isize defers = b->scopes[index].defers;
	run_bytecode_cleanup(b, defers, index);
	b->defers.count = defers;
	b->scopes.count -= 1;
}

gb_internal void run_bytecode_scope(RunBytecodeLowering *b, Slice<Ast *> stmts) {
	run_bytecode_begin_scope(b, true);
	for (Ast *stmt : stmts) {
		run_bytecode_statement(b, stmt);
		if (stmt->kind == Ast_ReturnStmt || stmt->kind == Ast_BranchStmt) break;
	}
	run_bytecode_end_scope(b);
}
gb_internal void run_bytecode_store(RunBytecodeLowering *b, Ast *lhs, RunBytecodeValue value, bool consume = false) {
	if (is_blank_ident(lhs)) return;
	Type *to = run_type_of(lhs);
	if (lhs->kind == Ast_IndexExpr && run_is_soa(type_deref(run_type_of(lhs->IndexExpr.expr)))) {
		run_bytecode_emit(b, RunBytecode_AssignStatement, value.offset, 0, 0, cast(u64)run_bytecode_operation(b, lhs, to, value.type));
		return;
	}
	i32 address = run_bytecode_address(b, lhs, true);
	value = run_bytecode_convert(b, value, to, lhs);
	run_bytecode_store_address(b, address, value.offset, cast(i32)run_size_of(to), consume && !value.borrowed);
}
gb_internal bool run_bytecode_loop_needs_stack_mark(RunBytecodeLowering *b, i32 mark) {
	Array<RunLoweredInstruction> *code = &b->procedure->lowering;
	for (isize i = mark+1; i < code->count; i++) {
		RunLoweredInstruction const &inst = (*code)[i];
		RunBytecodeOpcode op = inst.op;
		if (run_bytecode_inline_frame_operands(op) >= 0 || op == RunBytecode_NoInstruction || op == RunBytecode_Back ||
		    op == RunBytecode_IncrementAndJumpIfLessSigned || op == RunBytecode_IncrementAndJumpIfLessUnsigned || op == RunBytecode_Switch ||
		    op == RunBytecode_Mark || op == RunBytecode_Release) continue;
		if (op == RunBytecode_Scope && inst.c == 0) continue;
		if (op == RunBytecode_Unscope && (*code)[inst.c].c == 0) continue;
		return true;
	}
	(*code)[mark].op = RunBytecode_NoInstruction;
	return false;
}

gb_internal void run_bytecode_range(RunBytecodeLowering *b, Ast *node, Ast *label, Ast *name, Ast *index_name, Ast *expr, Ast *body, bool reverse) {
	RunBytecodeProcedure *p = b->procedure;
	i32 counted_body = -1;
	RunBytecodeBranch branch = {};
	branch.label = run_label_of(label); branch.loop = true;
	branch.break_depth = branch.continue_depth = cast(i32)b->defers.count;
	branch.scope_depth = cast(i32)b->scopes.count;
	branch.breaks.allocator = branch.continues.allocator = branch.falls.allocator = b->scratch;
	array_add(&b->branches, &branch);
	defer ({
		b->branches.count -= 1;
		array_free(&branch.breaks);
		array_free(&branch.continues);
		array_free(&branch.falls);
	});
	bool reference = name != nullptr && name->kind == Ast_UnaryExpr && name->UnaryExpr.op.kind == Token_And;
	if (reference) name = name->UnaryExpr.expr;
	Entity *e0 = name != nullptr && !is_blank_ident(name) ? entity_of_node(name) : nullptr;
	bool index_reference = index_name != nullptr && index_name->kind == Ast_UnaryExpr && index_name->UnaryExpr.op.kind == Token_And;
	if (index_reference) index_name = index_name->UnaryExpr.expr;
	Entity *e1 = index_name != nullptr && !is_blank_ident(index_name) ? entity_of_node(index_name) : nullptr;
	i32 value_slot = e0 != nullptr ? run_bytecode_bind(b, e0) : -1;
	i32 index_slot = e1 != nullptr ? run_bytecode_bind(b, e1) : -1;
	if (reference && e0 != nullptr) p->locals[*map_get(&p->local_indices, e0)].indirect = true;
	if (index_reference && e1 != nullptr) p->locals[*map_get(&p->local_indices, e1)].indirect = true;
	expr = unparen_expr(expr);
	i32 counter = run_bytecode_slot(p, 8);
	run_bytecode_emit(b, RunBytecode_Pointer, counter);
	i32 mark = run_bytecode_slot(p, 8);
	i32 mark_instruction = -1;
	i32 start = 0, exit = -1;
	i32 step_value = -1, data = -1, count = -1, width = -1;
	Type *element = nullptr;
	bool integer_range = expr->kind == Ast_BinaryExpr && (expr->BinaryExpr.op.kind == Token_RangeHalf || expr->BinaryExpr.op.kind == Token_RangeFull || expr->BinaryExpr.op.kind == Token_Ellipsis);
	bool inclusive = integer_range && expr->BinaryExpr.op.kind != Token_RangeHalf;
	bool bit_range = false;
	bool reverse_string = false;
	bool iterator_range = false;
	i32 high = -1, current = -1;
	if (integer_range) {
		element = e0 != nullptr ? e0->type : run_type_of(expr->BinaryExpr.left);
		if (!run_bytecode_plain_integer(element) || reference) { b->procedure->requires_ast = true; return; }
		RunBytecodeValue low = run_bytecode_expression(b, expr->BinaryExpr.left, element);
		RunBytecodeValue hi = run_bytecode_expression(b, expr->BinaryExpr.right, element);
		high = run_bytecode_widen(b, hi);
		current = run_bytecode_widen(b, low);
		mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
		if (reverse) {
			// Test the range before converting its exclusive upper limit to an inclusive limit.
			RunBytecodeValue valid = run_bytecode_binary(b, inclusive ? Token_LtEq : Token_Lt, element, low, hi, node, true);
			array_add(&branch.breaks, run_bytecode_branch_condition(b, valid));
			i32 lower = current; current = high; high = lower;
			if (!inclusive) {
				run_bytecode_emit(b, RunBytecode_AddImm, current, current, -1);
			}
		}
		start = cast(i32)p->lowering.count;
		RunBytecodeValue cond = run_bytecode_binary(b, reverse ? Token_GtEq : inclusive ? Token_LtEq : Token_Lt, element, RunBytecodeValue{current, element}, RunBytecodeValue{high, element}, node, true);
		exit = run_bytecode_branch_condition(b, cond);
		if (!inclusive && !reverse && run_size_of(element) == 8) counted_body = cast(i32)p->lowering.count;
		if (e0 != nullptr) {
			if (counted_body >= 0 && (e0->flags & EntityFlag_Value) != 0) {
				p->locals[*map_get(&p->local_indices, e0)].offset = current;
			} else {
				run_bytecode_emit(b, RunBytecode_Copy, value_slot, current, cast(i32)run_size_of(element));
			}
		}
	} else {
		Type *type = run_type_of(expr);
		Type *bt = base_type(type_deref(expr->tav.mode == Addressing_Type ? expr->tav.type : type));
		bit_range = bt->kind == Type_BitSet && run_size_of(bt) <= 16 && !reference;
		iterator_range = bt->kind == Type_Tuple && !reverse && !reference;
		if (bt->kind == Type_Map && !reference && !reverse) {
			i32 address = run_bytecode_address(b, expr);
			if (is_type_pointer(type)) run_bytecode_dereference_address(b, address, address, expr);
			RunBytecodeMapRange *range = gb_alloc_item(b->permanent, RunBytecodeMapRange);
			*range = {bt, run_bytecode_slot(p, 16), run_bytecode_slot(p, 8)};
			run_bytecode_emit(b, RunBytecode_MapBegin, range->capacity, address);
			mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
			start = cast(i32)p->lowering.count;
			exit = run_bytecode_emit(b, RunBytecode_MapNext, 0, address, counter, cast(u64)range);
			if (e0 != nullptr) run_bytecode_emit(b, RunBytecode_Load, value_slot, range->outputs, cast(i32)run_size_of(bt->Map.key));
			if (e1 != nullptr) {
				if (index_reference) run_bytecode_emit(b, RunBytecode_Reference, index_slot, range->outputs+8);
				else run_bytecode_emit(b, RunBytecode_Load, index_slot, range->outputs+8, cast(i32)run_size_of(bt->Map.value));
			}
			iterator_range = true; // MapNext advances the cursor and binds both results.
		} else if (iterator_range) {
			mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
			start = cast(i32)p->lowering.count;
			RunBytecodeValue tuple = run_bytecode_expression(b, expr);
			isize last = bt->Tuple.variables.count-1;
			RunBytecodeValue status = {tuple.offset + cast(i32)type_offset_of(bt, last, nullptr), bt->Tuple.variables[last]->type};
			exit = run_bytecode_branch_condition(b, status);
			if (e0 != nullptr) {
				RunBytecodeValue value = run_bytecode_convert(b, RunBytecodeValue{tuple.offset, bt->Tuple.variables[0]->type}, e0->type, expr);
				run_bytecode_emit(b, RunBytecode_Copy, value_slot, value.offset, cast(i32)run_size_of(e0->type));
			}
			if (e1 != nullptr && last == 2) {
				RunBytecodeValue index = {tuple.offset + cast(i32)type_offset_of(bt, 1, nullptr), bt->Tuple.variables[1]->type};
				index = run_bytecode_convert(b, index, e1->type, expr);
				run_bytecode_emit(b, RunBytecode_Copy, index_slot, index.offset, cast(i32)run_size_of(e1->type));
			}
		} else if (bit_range) {
			element = bt->BitSet.elem;
			i64 size = run_size_of(bt);
			i64 width = gb_min(8*size, bt->BitSet.upper-bt->BitSet.lower+1);
			i32 address = run_bytecode_address(b, expr);
			if (is_type_pointer(type)) run_bytecode_dereference_address(b, address, address, expr);
			i32 bits = run_bytecode_slot(p, size);
			run_bytecode_load_address(b, bits, address, cast(i32)size);
			i32 value = run_bytecode_slot(p, 8);
			if (size <= 8) {
				Type *bits_type = size == 8 ? t_u64 : size == 4 ? t_u32 : size == 2 ? t_u16 : t_u8;
				bits = run_bytecode_widen(b, RunBytecodeValue{bits, bits_type}, true);
				if (width < 64) {
					i32 mask = run_bytecode_slot(p, 8);
					run_bytecode_emit(b, RunBytecode_Pointer, mask, 0, 0, (1ull << width)-1);
					run_bytecode_emit(b, RunBytecode_And, bits, bits, mask);
				}
				mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
				start = cast(i32)p->lowering.count;
				exit = run_bytecode_emit(b, RunBytecode_Unless, 0, bits);
				run_bytecode_emit(b, reverse ? RunBytecode_NextBitReverse : RunBytecode_NextBit, value, bits, 0, cast(u64)bt->BitSet.lower);
			} else {
				RunBytecodeBitRange *range = gb_alloc_item(b->permanent, RunBytecodeBitRange);
				*range = {bt->BitSet.lower, cast(u64)width, value, reverse};
				mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
				start = cast(i32)p->lowering.count;
				exit = run_bytecode_emit(b, RunBytecode_BitRangeWide, 0, bits, counter, cast(u64)range);
			}
			if (e0 != nullptr) {
				RunBytecodeValue converted = run_bytecode_convert(b, RunBytecodeValue{value, t_i64}, e0->type, expr);
				run_bytecode_emit(b, RunBytecode_Copy, value_slot, converted.offset, cast(i32)run_size_of(e0->type));
			}
		} else {
			bool enum_range = bt->kind == Type_Enum && expr->tav.mode == Addressing_Type && !reference && run_size_of(bt) <= 8;
			bool soa = run_is_soa(bt) && !reference;
			if (!(enum_range || soa || bt->kind == Type_Array || bt->kind == Type_EnumeratedArray || bt->kind == Type_Slice ||
			      bt->kind == Type_DynamicArray || bt->kind == Type_FixedCapacityDynamicArray || bt == t_string || bt == t_string16)) {
				b->procedure->requires_ast = true;
				return;
			}
			bool string = bt == t_string || bt == t_string16;
			reverse_string = string && reverse;
			if (string && reference) {
				b->procedure->requires_ast = true;
				return;
			}
			data = run_bytecode_slot(p, 8);
			count = run_bytecode_slot(p, 8);
			if (enum_range) {
				element = expr->tav.type;
				isize size = run_size_of(element);
				run_bytecode_emit(b, RunBytecode_ConstantAddress, data, cast(i32)p->constants.count);
				run_bytecode_emit(b, RunBytecode_Pointer, count, 0, 0, cast(u64)bt->Enum.fields.count);
				for (Entity *field : bt->Enum.fields) {
					u64 bytes = 0;
					run_store(element, cast(u8 *)&bytes, run_exact_bits(field->Constant.value));
					array_add_elems(&p->constants, cast(u8 *)&bytes, size);
				}
			} else {
				i32 address = run_bytecode_address(b, expr);
				if (is_type_pointer(type)) run_bytecode_dereference_address(b, address, address, expr);
				if (soa) {
					data = address;
					run_bytecode_emit(b, RunBytecode_SoaCount, count, address, 0, cast(u64)bt);
					element = bt->Struct.soa_elem;
				} else if (bt->kind == Type_Array || bt->kind == Type_EnumeratedArray || bt->kind == Type_FixedCapacityDynamicArray) {
					data = address;
					if (bt->kind == Type_FixedCapacityDynamicArray) {
						element = bt->FixedCapacityDynamicArray.elem;
						i64 length_offset = type_offset_of(bt, 1, nullptr);
						if (length_offset <= INT_MAX) {
							run_bytecode_emit(b, RunBytecode_LoadOffset8, count, address, cast(i32)length_offset);
						} else {
							i32 length = run_bytecode_slot(p, 8);
							run_bytecode_emit(b, RunBytecode_Offset, length, address, 0, cast(u64)length_offset);
							run_bytecode_emit(b, RunBytecode_Load, count, length, 8);
						}
					} else {
						i64 length = bt->kind == Type_Array ? bt->Array.count : bt->EnumeratedArray.count;
						element = bt->kind == Type_Array ? bt->Array.elem : bt->EnumeratedArray.elem;
						run_bytecode_emit(b, RunBytecode_Pointer, count, 0, 0, cast(u64)length);
					}
				} else {
					run_bytecode_emit(b, RunBytecode_Sequence, data, address, count);
					element = bt->kind == Type_Slice ? bt->Slice.elem : bt->kind == Type_DynamicArray ? bt->DynamicArray.elem : t_rune;
				}
			}
			if (string || reverse) {
				width = run_bytecode_slot(p, 8);
				run_bytecode_emit(b, RunBytecode_Pointer, width, 0, 0, 1);
			}
			if (reverse_string) run_bytecode_emit(b, RunBytecode_Copy, counter, count, 8);
			mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
			start = cast(i32)p->lowering.count;
			if (reverse_string) {
				exit = run_bytecode_emit(b, RunBytecode_Unless, 0, counter);
			} else {
				RunBytecodeValue cond = run_bytecode_binary(b, Token_Lt, t_int, RunBytecodeValue{counter, t_int}, RunBytecodeValue{count, t_int}, node, true);
				exit = run_bytecode_branch_condition(b, cond);
			}
			if (!reverse && !string) {
				counted_body = cast(i32)p->lowering.count;
				current = counter;
				high = count;
			}
			i32 at = counter;
			if (reverse && !reverse_string) {
				at = run_bytecode_slot(p, 8);
				run_bytecode_emit(b, RunBytecode_Sub, at, count, counter);
				run_bytecode_emit(b, RunBytecode_Sub, at, at, width);
			}
			if (string) {
				i32 rune = e0 != nullptr ? value_slot : run_bytecode_slot(p, t_rune);
				if (reverse_string) {
					run_bytecode_emit(b, bt == t_string16 ? RunBytecode_DecodeUtf16Reverse : RunBytecode_DecodeUtf8Reverse, rune, data, counter);
				} else {
					run_bytecode_emit(b, bt == t_string16 ? RunBytecode_DecodeUtf16 : RunBytecode_DecodeUtf8, rune, data, counter,
					            cast(u64)count | (cast(u64)width << 32));
				}
			} else if (soa && e0 != nullptr) {
				run_bytecode_emit(b, RunBytecode_SoaLoad, value_slot, data, at, cast(u64)run_bytecode_operation(b, expr, bt));
			} else if (e0 != nullptr && !reference && base_type(element) == t_u8 && (e0->flags & EntityFlag_Value) != 0) {
				p->locals[*map_get(&p->local_indices, e0)].widened = true;
				run_bytecode_emit(b, RunBytecode_LoadByteAt, value_slot, data, at);
			} else if (e0 != nullptr) {
				i32 pointer = run_bytecode_slot(p, 8);
				i32 stride = run_bytecode_slot(p, 8);
				run_bytecode_emit(b, RunBytecode_Pointer, stride, 0, 0, cast(u64)run_size_of(element));
				run_bytecode_emit(b, RunBytecode_Mul, pointer, at, stride);
				run_bytecode_emit(b, RunBytecode_Add, pointer, data, pointer);
				if (reference) run_bytecode_emit(b, RunBytecode_Reference, value_slot, pointer);
				else run_bytecode_emit(b, RunBytecode_Load, value_slot, pointer, cast(i32)run_size_of(element));
			}
			step_value = at;
		}
	}
	if (e1 != nullptr && !iterator_range) {
		i32 at = integer_range || bit_range ? counter : step_value;
		Type *bt = integer_range ? nullptr : base_type(type_deref(run_type_of(expr)));
		if (bt != nullptr && bt->kind == Type_EnumeratedArray) {
			i32 minimum = run_bytecode_slot(p, 8); run_bytecode_emit(b, RunBytecode_Pointer, minimum, 0, 0, cast(u64)exact_value_to_i64(*bt->EnumeratedArray.min_value));
			i32 adjusted = run_bytecode_slot(p, 8); run_bytecode_emit(b, RunBytecode_Add, adjusted, at, minimum); at = adjusted;
		}
		run_bytecode_emit(b, RunBytecode_Copy, index_slot, at, cast(i32)run_size_of(e1->type));
	}
	run_bytecode_statement(b, body);
	for (i32 patch : branch.continues) run_bytecode_patch(b, patch);
	if (integer_range && (inclusive || reverse)) {
		RunBytecodeValue last = run_bytecode_binary(b, Token_CmpEq, element, RunBytecodeValue{current, element}, RunBytecodeValue{high, element}, node, true);
		array_add(&branch.breaks, run_bytecode_branch_condition(b, last, true));
	}
	if (!iterator_range) {
		if (integer_range || bit_range) {
			if (integer_range && counted_body < 0) run_bytecode_emit(b, RunBytecode_AddImm, current, current, reverse ? -1 : 1);
			if (e1 != nullptr) run_bytecode_emit(b, RunBytecode_AddImm, counter, counter, 1);
		} else if (!reverse_string && counted_body < 0) {
			run_bytecode_emit(b, RunBytecode_Add, counter, counter, width);
		}
	}
	bool keep_mark = run_bytecode_loop_needs_stack_mark(b, mark_instruction);
	if (keep_mark) run_bytecode_emit(b, RunBytecode_Release, mark);
	if (counted_body >= 0) {
		run_bytecode_emit(b, !integer_range || run_is_signed(element) ? RunBytecode_IncrementAndJumpIfLessSigned : RunBytecode_IncrementAndJumpIfLessUnsigned, counted_body, current, high);
	} else {
		run_bytecode_emit(b, RunBytecode_Back, start);
	}
	run_bytecode_patch(b, exit);
	for (i32 patch : branch.breaks) run_bytecode_patch(b, patch);
	if (keep_mark) run_bytecode_emit(b, RunBytecode_Release, mark);
}

gb_internal void run_bytecode_finish_switch(RunBytecodeLowering *b, RunBytecodeSwitch *table) {
	for (isize i = 1; i < table->cases.count; i++) {
		RunBytecodeSwitchCase item = table->cases[i];
		isize j = i;
		while (j > 0 && table->cases[j-1].low > item.low) {
			table->cases[j] = table->cases[j-1];
			j--;
		}
		table->cases[j] = item;
	}
	if (table->cases.count == 0) return;
	for (isize i = 1; i < table->cases.count; i++) {
		if (table->cases[i-1].high >= table->cases[i].low) {
			b->procedure->requires_ast = true;
			return;
		}
	}
	table->first = table->cases[0].low;
	u64 span = table->cases[table->cases.count-1].high - table->first;
	if (span >= 256) {
		table->cases = array_clone(b->permanent, table->cases);
		return;
	}
	table->dense = slice_make<i32>(b->permanent, cast(isize)(span+1));
	for_array(i, table->dense) table->dense[i] = table->otherwise;
	for (RunBytecodeSwitchCase const &item : table->cases) {
		for (u64 i = item.low-table->first; i <= item.high-table->first; i++) {
			table->dense[cast(isize)i] = item.target;
		}
	}
	table->cases = {};
}

gb_internal void run_bytecode_switch(RunBytecodeLowering *b, Ast *node) {
	ast_node(ss, SwitchStmt, node);
	run_bytecode_statement(b, ss->init);
	Type *type = ss->tag != nullptr ? run_type_of(ss->tag) : nullptr;
	RunBytecodeValue tag = {-1, type};
	if (ss->tag != nullptr) tag = run_bytecode_expression(b, ss->tag);
	RunBytecodeBranch branch = {};
	branch.label = run_label_of(ss->label);
	branch.break_depth = branch.continue_depth = cast(i32)b->defers.count;
	branch.scope_depth = cast(i32)b->scopes.count;
	branch.breaks.allocator = branch.continues.allocator = branch.falls.allocator = b->scratch;
	array_add(&b->branches, &branch);
	Slice<Ast *> clauses = ss->body->BlockStmt.stmts;
	Array<i32> targets = array_make<i32>(b->scratch, clauses.count);
	Array<i32> jumps = array_make<i32>(b->scratch);
	Array<i32> jump_clauses = array_make<i32>(b->scratch);
	RunBytecodeSwitch *table = nullptr;
	bool constant = run_bytecode_plain_integer(type) && (is_type_integer(core_type(type)) || is_type_boolean(type));
	for (Ast *clause : clauses) for (Ast *expr : clause->CaseClause.list) {
		Ast *e = unparen_expr(expr);
		if (e->tav.value().kind == ExactValue_Invalid && !(e->kind == Ast_BinaryExpr &&
		    (e->BinaryExpr.op.kind == Token_RangeHalf || e->BinaryExpr.op.kind == Token_RangeFull || e->BinaryExpr.op.kind == Token_Ellipsis) &&
		    e->BinaryExpr.left->tav.value().kind != ExactValue_Invalid && e->BinaryExpr.right->tav.value().kind != ExactValue_Invalid)) constant = false;
	}
	i32 dispatch = -1;
	if (constant) {
		table = gb_alloc_item(b->permanent, RunBytecodeSwitch); *table = {};
		table->cases.allocator = b->scratch; table->sign = run_is_signed(type);
		dispatch = run_bytecode_emit(b, RunBytecode_Switch, run_bytecode_widen(b, tag, true), 0, 0, cast(u64)table);
	} else {
		for_array(i, clauses) for (Ast *expr : clauses[i]->CaseClause.list) {
			RunBytecodeValue cond = {};
			Ast *e = unparen_expr(expr);
			if (type == nullptr) cond = run_bytecode_expression(b, e);
			else if (e->kind == Ast_BinaryExpr && (e->BinaryExpr.op.kind == Token_RangeHalf || e->BinaryExpr.op.kind == Token_RangeFull || e->BinaryExpr.op.kind == Token_Ellipsis)) {
				RunBytecodeValue low = run_bytecode_expression(b, e->BinaryExpr.left, type);
				RunBytecodeValue hi = run_bytecode_expression(b, e->BinaryExpr.right, type);
				RunBytecodeValue c0 = run_bytecode_binary(b, Token_GtEq, type, tag, low, e, true);
				RunBytecodeValue c1 = run_bytecode_binary(b, e->BinaryExpr.op.kind == Token_RangeHalf ? Token_Lt : Token_LtEq, type, tag, hi, e, true);
				cond = run_bytecode_binary(b, Token_And, t_bool, c0, c1, e, false);
			} else {
				RunBytecodeValue v = run_bytecode_expression(b, e, type);
				cond = run_bytecode_binary(b, Token_CmpEq, type, tag, v, e, true);
			}
			array_add(&jumps, run_bytecode_branch_condition(b, cond, true));
			array_add(&jump_clauses, cast(i32)i);
		}
		dispatch = run_bytecode_emit(b, RunBytecode_Jump);
	}
	i32 otherwise = -1;
	for_array(i, clauses) {
		targets[i] = cast(i32)b->procedure->lowering.count;
		for (i32 patch : branch.falls) run_bytecode_patch(b, patch);
		branch.falls.count = 0;
		if (clauses[i]->CaseClause.list.count == 0) otherwise = targets[i];
		run_bytecode_scope(b, clauses[i]->CaseClause.stmts);
		array_add(&branch.breaks, run_bytecode_emit(b, RunBytecode_Jump));
	}
	for (i32 patch : branch.breaks) run_bytecode_patch(b, patch);
	if (otherwise < 0) otherwise = cast(i32)b->procedure->lowering.count;
	if (table != nullptr) {
		table->otherwise = otherwise;
		for_array(i, clauses) for (Ast *expr : clauses[i]->CaseClause.list) {
			Ast *e = unparen_expr(expr);
			u64 low = 0, high = 0;
			if (e->kind == Ast_BinaryExpr && (e->BinaryExpr.op.kind == Token_RangeHalf || e->BinaryExpr.op.kind == Token_RangeFull || e->BinaryExpr.op.kind == Token_Ellipsis)) {
				low = run_exact_bits(e->BinaryExpr.left->tav.value()); high = run_exact_bits(e->BinaryExpr.right->tav.value());
				if (e->BinaryExpr.op.kind == Token_RangeHalf) {
					if (low == high) continue;
					high -= 1;
				}
			} else low = high = run_exact_bits(e->tav.value());
			if (table->sign) { low ^= 1ull<<63; high ^= 1ull<<63; }
			if (low <= high) array_add(&table->cases, RunBytecodeSwitchCase{low, high, targets[i]});
		}
		run_bytecode_finish_switch(b, table);
	} else {
		b->procedure->lowering[dispatch].a = otherwise;
		for_array(i, jumps) b->procedure->lowering[jumps[i]].a = targets[jump_clauses[i]];
	}
	b->branches.count -= 1;
	array_free(&targets); array_free(&jumps); array_free(&jump_clauses);
	array_free(&branch.breaks); array_free(&branch.continues); array_free(&branch.falls);
}

gb_internal void run_bytecode_type_switch(RunBytecodeLowering *b, Ast *node) {
	ast_node(ts, TypeSwitchStmt, node);
	ast_node(as, AssignStmt, ts->tag);
	RunBytecodeProcedure *p = b->procedure;
	Ast *x = as->rhs[0];
	bool reference = as->lhs[0]->kind == Ast_UnaryExpr;
	Type *type = run_type_of(x);
	Type *subject = base_type(type_deref(type));
	bool any = is_type_any(subject);
	i32 address = run_bytecode_address(b, x);
	if (is_type_pointer(type)) {
		i32 pointer = run_bytecode_slot(p, 8);
		run_bytecode_emit(b, RunBytecode_Load, pointer, address, 8);
		run_bytecode_emit(b, RunBytecode_Deref, pointer, pointer, 0, cast(u64)x);
		address = pointer;
	}
	i32 payload = address;
	i32 tag = run_bytecode_slot(p, 8);
	bool maybe_pointer = !any && is_type_union_maybe_pointer(subject);
	if (any) {
		payload = run_bytecode_slot(p, 8);
		run_bytecode_emit(b, RunBytecode_Load, payload, address, 8);
		run_bytecode_emit(b, RunBytecode_Pointer, tag);
		i32 skip = run_bytecode_emit(b, RunBytecode_Unless, 0, payload);
		i32 tag_address = run_bytecode_slot(p, 8);
		run_bytecode_emit(b, RunBytecode_Offset, tag_address, address, 0, 8);
		run_bytecode_emit(b, RunBytecode_Load, tag, tag_address, 8);
		run_bytecode_patch(b, skip);
	} else if (maybe_pointer) {
		run_bytecode_emit(b, RunBytecode_Load, tag, address, 8);
		run_bytecode_emit(b, RunBytecode_Not, tag, tag);
		run_bytecode_emit(b, RunBytecode_Not, tag, tag);
	} else {
		i64 size = union_tag_size(subject);
		if (size == 0) {
			run_bytecode_emit(b, RunBytecode_Pointer, tag);
		} else {
			i32 tag_address = run_bytecode_slot(p, 8);
			run_bytecode_emit(b, RunBytecode_Offset, tag_address, address, 0, cast(u64)align_formula(subject->Union.variant_block_size, size));
			run_bytecode_emit(b, RunBytecode_Load, tag, tag_address, cast(i32)size);
			tag = run_bytecode_widen(b, RunBytecodeValue{tag, union_tag_type(subject)});
		}
	}

	RunBytecodeSwitch *table = gb_alloc_item(b->permanent, RunBytecodeSwitch);
	*table = {};
	table->cases.allocator = b->scratch;
	table->otherwise = -1;
	run_bytecode_emit(b, RunBytecode_Switch, tag, 0, 0, cast(u64)table);
	RunBytecodeBranch branch = {};
	branch.label = run_label_of(ts->label);
	branch.break_depth = cast(i32)b->defers.count;
	branch.scope_depth = cast(i32)b->scopes.count;
	branch.breaks.allocator = b->scratch;
	array_add(&b->branches, &branch);
	for (Ast *clause : ts->body->BlockStmt.stmts) {
		ast_node(cc, CaseClause, clause);
		i32 target = cast(i32)p->lowering.count;
		if (cc->list.count == 0) table->otherwise = target;
		bool narrow = false;
		bool deref_shim = false;
		for (Ast *expr : cc->list) {
			Type *variant = expr->tav.mode == Addressing_Type ? expr->tav.type : nullptr;
			bool nil = variant == nullptr || is_type_untyped_nil(variant);
			u64 key = 0;
			if (!nil) {
				Type *match_variant = variant;
				if (!any && !maybe_pointer) {
					if (Type *vt = type_info_variant_shim_type(subject, variant)) {
						match_variant = vt;
						if (cc->list.count == 1) deref_shim = true;
					}
				}
				key = any ? run_typeid(variant) : maybe_pointer ? 1 : cast(u64)union_variant_index_checked(subject, match_variant);
				narrow = cc->list.count == 1;
			}
			array_add(&table->cases, RunBytecodeSwitchCase{key, key, target});
		}
		Entity *e = cc->implicit_entity;
		if (e != nullptr && !is_blank_ident(e->token)) {
			i32 slot = run_bytecode_bind(b, e);
			i32 source = narrow ? payload : address;
			if (deref_shim) {
				i32 derefed = run_bytecode_slot(p, 8);
				run_bytecode_emit(b, RunBytecode_Load, derefed, source, 8);
				source = derefed;
			}
			if (reference) {
				p->locals[p->locals.count-1].indirect = true;
				run_bytecode_emit(b, RunBytecode_Reference, slot, source);
			} else {
				run_bytecode_emit(b, RunBytecode_Load, slot, source, cast(i32)run_size_of(e->type));
			}
		}
		run_bytecode_scope(b, cc->stmts);
		array_add(&branch.breaks, run_bytecode_emit(b, RunBytecode_Jump));
	}
	for (i32 patch : branch.breaks) run_bytecode_patch(b, patch);
	if (table->otherwise < 0) table->otherwise = cast(i32)p->lowering.count;
	run_bytecode_finish_switch(b, table);
	b->branches.count -= 1;
	array_free(&branch.breaks);
}

gb_internal void run_bytecode_statement(RunBytecodeLowering *b, Ast *node) {
	if (node == nullptr || b->procedure->requires_ast) return;
	u16 previous = b->flags;
	b->flags = run_state_flags(b->flags, node->state_flags);
	defer (b->flags = previous);
	RunBytecodeProcedure *p = b->procedure;
	switch (node->kind) {
	case Ast_EmptyStmt: case Ast_BadStmt: case Ast_UsingStmt: return;
	case Ast_BlockStmt: {
		RunBytecodeBranch branch = {};
		Ast *label = node->BlockStmt.label;
		if (label != nullptr) run_bytecode_begin_label(b, &branch, label);
		run_bytecode_scope(b, node->BlockStmt.stmts);
		if (label != nullptr) run_bytecode_end_label(b, &branch);
		return;
	}
	case Ast_ExprStmt: {
		Ast *expr = unparen_expr(node->ExprStmt.expr);
		if (expr->kind == Ast_CallExpr && expr->CallExpr.proc->kind == Ast_BasicDirective && expr->CallExpr.proc->BasicDirective.name.string == "insert") {
			for (Ast *s : expr->CallExpr.run_code) run_bytecode_statement(b, s);
		} else {
			Ast *previous_call = b->standalone_call;
			b->standalone_call = expr;
			run_bytecode_expression(b, expr);
			b->standalone_call = previous_call;
		}
		return;
	}
	case Ast_ValueDecl: {
		ast_node(vd, ValueDecl, node);
		if (!vd->is_mutable) return;
		for (Ast *name : vd->names) {
			Entity *e = entity_of_node(name);
			if (e != nullptr && (e->flags & EntityFlag_Static)) {
				if (vd->names.count != 1) b->procedure->requires_ast = true;
				else run_bytecode_emit(b, RunBytecode_StaticDeclaration, 0, 0, 0, cast(u64)node);
				return;
			}
			if (e != nullptr && !is_blank_ident(name)) run_bytecode_bind(b, e);
		}
		if (vd->values.count == 1 && vd->names.count > 1) {
			RunBytecodeValue tuple = run_bytecode_expression(b, vd->values[0]);
			for_array(i, vd->names) {
				Entity *e = entity_of_node(vd->names[i]);
				if (e == nullptr || is_blank_ident(vd->names[i])) continue;
				RunBytecodeValue v = {tuple.offset + cast(i32)type_offset_of(tuple.type, i, nullptr), tuple.type->Tuple.variables[i]->type};
				v = run_bytecode_convert(b, v, e->type, node);
				run_bytecode_emit(b, RunBytecode_Copy, run_bytecode_local_offset(b, e), v.offset, cast(i32)run_size_of(e->type));
			}
		} else for_array(i, vd->names) {
			Entity *e = entity_of_node(vd->names[i]);
			Ast *init = i < vd->values.count ? vd->values[i] : nullptr;
			if (e == nullptr || is_blank_ident(vd->names[i])) { if (init != nullptr) run_bytecode_expression(b, init); continue; }
			i32 local = run_bytecode_local_offset(b, e);
			if (init == nullptr) {
				run_bytecode_emit(b, RunBytecode_Zero, local, cast(i32)run_size_of(e->type));
			} else if (init->kind != Ast_Uninit) {
				RunBytecodeValue v = run_bytecode_expression(b, init, e->type);
				run_bytecode_copy_value(b, local, v, cast(i32)run_size_of(e->type), true);
			}
		}
		return;
	}
	case Ast_AssignStmt: {
		ast_node(as, AssignStmt, node);
		if (as->op.kind == Token_Eq) {
			if (as->lhs.count > 1 && as->rhs.count == 1) {
				RunBytecodeValue tuple = run_bytecode_expression(b, as->rhs[0]);
				for_array(i, as->lhs) run_bytecode_store(b, as->lhs[i], RunBytecodeValue{tuple.offset + cast(i32)type_offset_of(tuple.type, i, nullptr), tuple.type->Tuple.variables[i]->type});
			} else {
				Array<RunBytecodeValue> values = array_make<RunBytecodeValue>(b->scratch);
				for_array(i, as->lhs) array_add(&values, run_bytecode_expression(b, as->rhs[i], is_blank_ident(as->lhs[i]) ? nullptr : run_type_of(as->lhs[i])));
				for_array(i, as->lhs) run_bytecode_store(b, as->lhs[i], values[i], as->lhs.count == 1);
				array_free(&values);
			}
		} else {
			TokenKind token = cast(TokenKind)(cast(i32)as->op.kind - (Token_AddEq - Token_Add));
			Type *type = run_type_of(as->lhs[0]);
			if (token == Token_CmpAnd || token == Token_CmpOr) {
				RunBytecodeValue lhs = run_bytecode_expression(b, as->lhs[0], type);
				i32 result = run_bytecode_slot(p, type);
				i32 size = cast(i32)run_size_of(type);
				run_bytecode_emit(b, RunBytecode_Copy, result, lhs.offset, size);
				i32 end = run_bytecode_branch_value(b, token == Token_CmpOr, lhs);
				RunBytecodeValue rhs = run_bytecode_expression(b, as->rhs[0], type);
				run_bytecode_emit(b, RunBytecode_Copy, result, rhs.offset, size);
				run_bytecode_patch(b, end);
				i32 address = run_bytecode_address(b, as->lhs[0], true);
				run_bytecode_emit(b, RunBytecode_Store, address, result, size);
			} else {
				i32 address = run_bytecode_address(b, as->lhs[0], true);
				i32 local = -1;
				RunLoweredInstruction const &last = p->lowering[p->lowering.count-1];
				if (last.op == RunBytecode_Address && last.a == address && run_bytecode_plain_integer(type) && run_size_of(type) == 8) {
					local = last.b;
					p->lowering.count -= 1;
				}
				RunBytecodeValue rhs = run_bytecode_read_now(b, as->rhs[0], token == Token_Shl || token == Token_Shr ? run_type_of(as->rhs[0]) : type);
				if (local >= 0) {
					run_bytecode_binary(b, token, type, RunBytecodeValue{local, type}, rhs, node, false, true, local);
					return;
				}
				i32 old = run_bytecode_slot(p, type);
				run_bytecode_emit(b, RunBytecode_Load, old, address, cast(i32)run_size_of(type));
				RunBytecodeValue v = run_bytecode_binary(b, token, type, RunBytecodeValue{old, type}, rhs, node, false);
				run_bytecode_emit(b, RunBytecode_Store, address, v.offset, cast(i32)run_size_of(type));
			}
		}
		return;
	}
	case Ast_IfStmt: {
		ast_node(is, IfStmt, node);
		run_bytecode_begin_scope(b, false);
		RunBytecodeBranch branch = {};
		if (is->label != nullptr) run_bytecode_begin_label(b, &branch, is->label);
		isize defers = b->defers.count;
		run_bytecode_statement(b, is->init);
		Ast *condition = unparen_expr(is->cond);
		if (condition->tav.mode == Addressing_Constant && condition->tav.value().kind == ExactValue_Bool) {
			run_bytecode_statement(b, condition->tav.value().value_bool ? is->body : is->else_stmt);
			run_bytecode_cleanup(b, defers, b->scopes.count);
			b->defers.count = defers;
			if (is->label != nullptr) run_bytecode_end_label(b, &branch);
			run_bytecode_end_scope(b);
			return;
		}
		RunBytecodeValue cond = run_bytecode_read_now(b, is->cond);
		i32 otherwise = run_bytecode_branch_condition(b, cond);
		run_bytecode_statement(b, is->body);
		if (is->else_stmt != nullptr) {
			i32 done = run_bytecode_emit(b, RunBytecode_Jump);
			run_bytecode_patch(b, otherwise);
			run_bytecode_statement(b, is->else_stmt);
			run_bytecode_patch(b, done);
		} else {
			run_bytecode_patch(b, otherwise);
		}
		run_bytecode_cleanup(b, defers, b->scopes.count);
		b->defers.count = defers;
		if (is->label != nullptr) run_bytecode_end_label(b, &branch);
		run_bytecode_end_scope(b);
		return;
	}
	case Ast_WhenStmt:
		run_bytecode_statement(b, node->WhenStmt.determined_cond ? node->WhenStmt.body : node->WhenStmt.else_stmt); return;
	case Ast_RangeStmt: {
		ast_node(rs, RangeStmt, node);
		run_bytecode_range(b, node, rs->label, rs->vals.count > 0 ? rs->vals[0] : nullptr, rs->vals.count > 1 ? rs->vals[1] : nullptr, rs->expr, rs->body, rs->reverse);
		return;
	}
	case Ast_UnrollRangeStmt: {
		ast_node(rs, UnrollRangeStmt, node);
		run_bytecode_range(b, node, nullptr, rs->val0, rs->val1, rs->expr, rs->body, false); return;
	}
	case Ast_SwitchStmt: run_bytecode_switch(b, node); return;
	case Ast_TypeSwitchStmt: run_bytecode_type_switch(b, node); return;
	case Ast_ForStmt: {
		ast_node(fs, ForStmt, node);
		RunBytecodeBranch branch = {}; branch.label = run_label_of(fs->label); branch.loop = true;
		branch.breaks.allocator = branch.continues.allocator = branch.falls.allocator = b->scratch;
		branch.break_depth = branch.continue_depth = cast(i32)b->defers.count;
		branch.scope_depth = cast(i32)b->scopes.count;
		array_add(&b->branches, &branch);
		run_bytecode_statement(b, fs->init);
		i32 mark = run_bytecode_slot(p, 8);
		i32 mark_instruction = run_bytecode_emit(b, RunBytecode_Mark, mark);
		i32 start = cast(i32)p->lowering.count;
		i32 end = -1;
		if (fs->cond != nullptr) { RunBytecodeValue cond = run_bytecode_read_now(b, fs->cond); end = run_bytecode_branch_condition(b, cond); }
		run_bytecode_statement(b, fs->body);
		for (i32 patch : branch.continues) run_bytecode_patch(b, patch);
		run_bytecode_statement(b, fs->post);
		bool keep_mark = run_bytecode_loop_needs_stack_mark(b, mark_instruction);
		if (keep_mark) run_bytecode_emit(b, RunBytecode_Release, mark);
		run_bytecode_emit(b, RunBytecode_Back, start);
		if (end >= 0) run_bytecode_patch(b, end);
		for (i32 patch : branch.breaks) run_bytecode_patch(b, patch);
		if (keep_mark) run_bytecode_emit(b, RunBytecode_Release, mark);
		b->branches.count -= 1;
		array_free(&branch.breaks); array_free(&branch.continues);
		return;
	}
	case Ast_ReturnStmt: {
		ast_node(rs, ReturnStmt, node);
		if (rs->results.count == 1 && p->type->results != nullptr && !p->type->has_named_results &&
		    p->type->results->Tuple.variables.count == 1) {
			Type *type = p->type->results->Tuple.variables[0]->type;
			bool can_borrow = b->defers.count == 0 && !b->may_defer;
			RunBytecodeValue value = can_borrow ? run_bytecode_read_now(b, rs->results[0], type) : run_bytecode_expression(b, rs->results[0], type);
			run_bytecode_cleanup(b, 0, 0);
			run_bytecode_emit(b, RunBytecode_Return, value.offset);
			return;
		}
		if (rs->results.count == 1 && p->type->results != nullptr && p->type->results->Tuple.variables.count > 1) {
			RunBytecodeValue tuple = run_bytecode_expression(b, rs->results[0]);
			for_array(i, p->type->results->Tuple.variables) {
				Type *t = p->type->results->Tuple.variables[i]->type;
				RunBytecodeValue v = run_bytecode_convert(b, RunBytecodeValue{tuple.offset + cast(i32)type_offset_of(tuple.type, i, nullptr), tuple.type->Tuple.variables[i]->type}, t, node);
				run_bytecode_emit(b, RunBytecode_Copy, p->result + cast(i32)type_offset_of(p->type->results, i, nullptr), v.offset, cast(i32)run_size_of(t));
			}
		} else if (rs->results.count > 0) {
			Array<RunBytecodeValue> values = array_make<RunBytecodeValue>(b->scratch);
			for_array(i, rs->results) array_add(&values, run_bytecode_expression(b, rs->results[i], p->type->results->Tuple.variables[i]->type));
			for_array(i, values) run_bytecode_emit(b, RunBytecode_Copy, p->result + cast(i32)type_offset_of(p->type->results, i, nullptr), values[i].offset, cast(i32)run_size_of(values[i].type));
			array_free(&values);
		}
		run_bytecode_return(b);
		return;
	}
	case Ast_DeferStmt: {
		p->has_defer = true;
		i32 count_slot = run_bytecode_slot(p, 8);
		run_bytecode_emit(b, RunBytecode_DeferCount, count_slot);
		array_add(&b->defers, RunBytecodeDefer{node->DeferStmt.stmt, nullptr, count_slot});
		return;
	}
	case Ast_BranchStmt: {
		ast_node(bs, BranchStmt, node);
		run_bytecode_branch(b, bs->token.kind, bs->label);
		return;
	}
	default: b->procedure->requires_ast = true; return;
	}
}

gb_internal bool run_bytecode_has_branch_target(RunBytecodeOpcode op) {
	return (op >= RunBytecode_Jump && op <= RunBytecode_Back) ||
	       (op >= RunBytecode_JumpEq && op <= RunBytecode_IncrementAndJumpIfLessUnsigned) || op == RunBytecode_MapNext || op == RunBytecode_BitRangeWide ||
	       op == RunBytecode_TokenizerReadAscii || op == RunBytecode_TokenizerAdvanceAscii;
}

gb_internal bool run_bytecode_uses_side_table(RunLoweredInstruction const &inst) {
	switch (inst.op) {
	case RunBytecode_EvaluateAddress: case RunBytecode_AssignStatement:
	case RunBytecode_Deref: case RunBytecode_DerefLoadPointer: case RunBytecode_DerefOffset:
	case RunBytecode_DerefLoadOffset1: case RunBytecode_DerefLoadOffset2: case RunBytecode_DerefLoadOffset4:
	case RunBytecode_DerefLoadOffset8: case RunBytecode_DerefLoadOffset16: case RunBytecode_NextBit: case RunBytecode_NextBitReverse:
	case RunBytecode_DerefStoreOffset1: case RunBytecode_DerefStoreOffset2: case RunBytecode_DerefStoreOffset4:
	case RunBytecode_DerefStoreOffset8: case RunBytecode_DerefStoreOffset16:
	case RunBytecode_DerefWidenU8: case RunBytecode_DerefWidenI8: case RunBytecode_DerefWidenU16:
	case RunBytecode_DerefWidenI16: case RunBytecode_DerefWidenU32: case RunBytecode_DerefWidenI32:
	case RunBytecode_Index: case RunBytecode_IndexLoad1: case RunBytecode_IndexLoad2: case RunBytecode_IndexLoad4: case RunBytecode_IndexLoad8:
	case RunBytecode_IndexWidenU8:
	case RunBytecode_QuoI: case RunBytecode_QuoU: case RunBytecode_ModI: case RunBytecode_ModU:
	case RunBytecode_Slice: case RunBytecode_DecodeUtf8: case RunBytecode_DecodeUtf16: case RunBytecode_BitRangeWide:
	case RunBytecode_BitIn: case RunBytecode_BitNotIn: case RunBytecode_UnionPointer:
	case RunBytecode_MapNext: case RunBytecode_SoaLoad: case RunBytecode_SoaCount: case RunBytecode_SimdSelectByte16:
	case RunBytecode_Convert: case RunBytecode_Arithmetic: case RunBytecode_Compare: case RunBytecode_IsNil: case RunBytecode_TypeAssertion:
		return true;
	default: return false;
	}
}

gb_internal void run_bytecode_finish_code(RunBytecodeLowering *b) {
	RunBytecodeProcedure *p = b->procedure;
	// Keep incoming branch markers until each position gets its compacted index.
	Array<i32> targets = array_make<i32>(b->scratch, p->lowering.count+1);
	for (RunLoweredInstruction const &inst : p->lowering) {
		if (run_bytecode_has_branch_target(inst.op)) targets[inst.a] = 1;
		if (inst.op == RunBytecode_Switch) {
			RunBytecodeSwitch *table = cast(RunBytecodeSwitch *)inst.value;
			targets[table->otherwise] = 1;
			for (RunBytecodeSwitchCase const &item : table->cases) targets[item.target] = 1;
			for (i32 slot : table->dense) targets[slot] = 1;
		}
	}
	isize count = 0, extra_count = 0;
	for_array(i, p->lowering) {
		RunLoweredInstruction &inst = p->lowering[i];
		targets[i] = cast(i32)count;
		bool empty_scope = (inst.op == RunBytecode_Scope && inst.c == 0) ||
		                   (inst.op == RunBytecode_Unscope && p->lowering[inst.c].c == 0);
		bool unnecessary_defer_count = !b->may_defer && (inst.op == RunBytecode_DeferCount || inst.op == RunBytecode_DrainDefers);
		if (empty_scope || unnecessary_defer_count) inst.op = RunBytecode_NoInstruction;
		if (inst.op == RunBytecode_NoInstruction) continue;
		count += 1;
		extra_count += run_bytecode_uses_side_table(inst);
		if ((inst.op != RunBytecode_Copy8 && inst.op != RunBytecode_Copy4) || targets[i+1] || i+1 == p->lowering.count) continue;
		RunLoweredInstruction &next = p->lowering[i+1];
		if (next.a < INT16_MIN || next.a > INT16_MAX || next.b < 0 || next.b > UINT16_MAX) continue;
		if (inst.op == RunBytecode_Copy8 && next.op == RunBytecode_Copy8) inst.op = RunBytecode_Copy8Copy8;
		else if (inst.op == RunBytecode_Copy8 && next.op == RunBytecode_Copy4) inst.op = RunBytecode_Copy8Copy4;
		else if (inst.op == RunBytecode_Copy4 && next.op == RunBytecode_Copy8) inst.op = RunBytecode_Copy4Copy8;
		else continue;
		inst.c = cast(i32)((cast(u32)cast(u16)next.a << 16) | cast(u16)next.b);
		next.op = RunBytecode_NoInstruction;
	}
	if (extra_count > UINT16_MAX+1) {
		b->procedure->requires_ast = true;
		return;
	}
	targets[p->lowering.count] = cast(i32)count;
	p->code = array_make<RunBytecodeInstruction>(b->permanent, count);
	p->extras = array_make<u64>(b->permanent, extra_count);
	isize extra = 0;
	isize target = 0;
	for (RunLoweredInstruction const &old : p->lowering) {
		if (old.op == RunBytecode_NoInstruction) continue;
		RunBytecodeInstruction inst = {old.op, 0, old.a, old.b, old.c};
		if (run_bytecode_has_branch_target(old.op)) {
			inst.a = targets[old.a];
		}
		if (old.op == RunBytecode_Switch) {
			RunBytecodeSwitch *table = cast(RunBytecodeSwitch *)old.value;
			for (RunBytecodeSwitchCase &item : table->cases) item.target = targets[item.target];
			for (i32 &slot : table->dense) slot = targets[slot];
			table->otherwise = targets[table->otherwise];
		}
		switch (old.op) {
		case RunBytecode_Switch: case RunBytecode_Pointer: case RunBytecode_Call: case RunBytecode_Global:
		case RunBytecode_EvaluateExpression: case RunBytecode_Default: case RunBytecode_StaticDeclaration: case RunBytecode_DeferCall:
			inst.flags = old.flags;
			inst.b = cast(i32)old.value;
			inst.c = cast(i32)(old.value >> 32);
			break;
		case RunBytecode_EvaluateAddress: case RunBytecode_AssignStatement:
			inst.flags = old.flags;
			inst.c = cast(i32)extra;
			p->extras[extra++] = old.value;
			break;
		case RunBytecode_Offset:
			inst.c = cast(i32)old.value;
			break;
		case RunBytecode_Shl: case RunBytecode_Shr: case RunBytecode_Sar: case RunBytecode_StringEqual:
		case RunBytecode_IntegerConvert: case RunBytecode_BitInZero: case RunBytecode_OverflowAdd: case RunBytecode_MinMax: case RunBytecode_PromotedPointer:
		case RunBytecode_TokenizerReadAscii:
			inst.flags = cast(u16)old.value;
			break;
		case RunBytecode_Scope: case RunBytecode_Unscope:
			inst.c = 0;
			break;
		default:
			if (run_bytecode_uses_side_table(old)) {
				inst.flags = cast(u16)extra;
				p->extras[extra++] = old.value;
			} else {
				GB_ASSERT(old.value == 0);
			}
			break;
		}
		p->code[target++] = inst;
	}
}

gb_internal bool run_bytecode_lower_core_scan(RunBytecodeLowering *b, Entity *entity) {
	if (entity == nullptr || entity->pkg == nullptr || build_context.overlay_file.len != 0) return false;
	String collection_path = {};
	RunBytecodeOpcode op = RunBytecode_NoInstruction;
	if (entity->pkg->name == "bytes" && entity->token.string == "index_byte") {
		collection_path = str_lit("bytes");
		op = RunBytecode_IndexByte;
	} else if (entity->pkg->name == "odin_tokenizer") {
		collection_path = str_lit("odin/tokenizer");
		if (entity->token.string == "keyword_hash") op = RunBytecode_KeywordHash;
	}
	if (op == RunBytecode_NoInstruction || entity->pkg != try_get_core_package(&global_checker_ptr.load()->info, collection_path)) return false;
	RunBytecodeProcedure *p = b->procedure;
	if (op == RunBytecode_KeywordHash) {
		if (p->parameters.count != 1 || p->parameters[0].size != 16 || p->result_size != 4) return false;
		run_bytecode_emit(b, op, p->result, p->parameters[0].offset);
	} else {
		if (p->parameters.count != 2 || p->parameters[0].size != 16 || p->parameters[1].size != 1 || p->result_size != 8) return false;
		run_bytecode_emit(b, op, p->result, p->parameters[0].offset, p->parameters[1].offset);
	}
	return true;
}

gb_internal RunBytecodeProcedure *run_bytecode_lower(DeclInfo *decl) {
	if (RunBytecodeProcedure **found = map_get(&run_bytecode_procedures, decl)) return *found;
	if (run_current_lane.group != nullptr) {
		Entity *e = decl->entity.load();
		run_lane_miss(run_current_lane.node, "bytecode body", e != nullptr ? e->token.string : str_lit("<literal>"));
		return nullptr;
	}
	Arena *scratch = get_arena(ThreadArena_Temporary);
	ArenaTempGuard scratch_scope(scratch);
	RunBytecodeLowering b = {};
	b.scratch = arena_allocator(scratch);
	b.permanent = arena_allocator(get_arena(ThreadArena_Permanent));
	RunBytecodeProcedure *p = gb_alloc_item(b.permanent, RunBytecodeProcedure);
	b.procedure = p;
	*p = {};
	p->decl = decl;
	p->return_snapshot = -1;
	p->type = &base_type(decl->proc->proc_info->type)->Proc;
	p->has_context = p->type->calling_convention == ProcCC_Odin;
	p->lowering.allocator = b.scratch;
	p->constants.allocator = p->locals.allocator = b.scratch;
	p->building = true;
	map_set(&run_bytecode_procedures, decl, p);
	b.branches.allocator = b.defers.allocator = b.scopes.allocator = b.scratch;
	if (p->type->params != nullptr) {
		p->parameters = array_make<RunBytecodeParameter>(b.permanent, 0, p->type->params->Tuple.variables.count);
		for_array(i, p->type->params->Tuple.variables) {
			Entity *e = p->type->params->Tuple.variables[i];
			if (e->kind == Entity_Variable) {
				array_add(&p->parameters, RunBytecodeParameter{cast(i32)i, run_bytecode_bind(&b, e), cast(i32)run_size_of(e->type)});
			}
		}
	}
	p->result = run_bytecode_slot(p, p->type->results);
	if (p->type->results != nullptr) {
		p->result_size = p->type->results->Tuple.variables.count == 1 ? cast(i32)run_size_of(p->type->results->Tuple.variables[0]->type) : cast(i32)run_size_of(p->type->results);
		if (p->type->has_named_results) run_bytecode_emit(&b, RunBytecode_Zero, p->result, p->result_size);
		for_array(i, p->type->results->Tuple.variables) {
			Entity *e = p->type->results->Tuple.variables[i];
			i32 offset = p->result + cast(i32)type_offset_of(p->type->results, i, nullptr);
			map_set(&p->local_indices, e, cast(i32)p->locals.count);
			array_add(&p->locals, RunBytecodeBinding{offset});
			if (e->kind == Entity_Variable && (e->Variable.param_value.kind == ParameterValue_Constant || e->Variable.param_value.kind == ParameterValue_Value)) {
				run_bytecode_emit(&b, RunBytecode_Default, offset, 0, 0, cast(u64)e);
			}
		}
	}
	if (RunLaneBuiltin kind = run_lane_builtin_kind(decl->entity.load())) {
		run_bytecode_emit(&b, RunBytecode_Lane, p->result, kind);
	} else if (!run_bytecode_lower_core_scan(&b, decl->entity.load())) {
		run_bytecode_statement(&b, decl->proc->proc_info->body);
	}
	run_bytecode_emit(&b, RunBytecode_Return, p->result);
	if (!p->requires_ast) run_bytecode_finish_code(&b);
	if (!p->requires_ast) {
		p->constants = array_clone(b.permanent, p->constants);
		p->locals = array_clone(b.permanent, p->locals);
	} else {
		p->constants = {};
		p->locals = {};
		map_destroy(&p->local_indices);
		p->local_indices = {};
	}
	p->lowering = {};
	p->building = false;
	return p;
}

gb_internal u8 *run_bytecode_local(RunFrame *f, Entity *e) {
	RunBytecodeProcedure *p = f->bytecode;
	i32 *index = map_get(&p->local_indices, e);
	if (index == nullptr) return nullptr;
	RunBytecodeBinding const &binding = p->locals[*index];
	u8 *address = f->bytecode_memory + binding.offset;
	return binding.indirect ? *cast(u8 **)address : address;
}



// Each lane indexes its own frames. Reentry uses slots above the current depth.

gb_internal RUN_NOINLINE RunFrame *run_bytecode_make_frame(RunLane *r, RunBytecodeProcedure *p, u8 *memory, u8 *context) {
	RunFrame *frame = &r->bytecode_frames[r->depth-1];
	*frame = {};
	frame->defers.allocator = heap_allocator();
	frame->entity = p->decl->entity.load();
	frame->context = context;
	frame->results = p->type->results;
	frame->result_data = memory+p->result;
	frame->bytecode = p;
	frame->bytecode_memory = memory;
	return frame;
}

gb_internal __forceinline RunFrame *run_bytecode_get_frame(RunLane *r, RunFrame *frame, RunBytecodeProcedure *p, u8 *memory, u8 *context) {
	return frame != nullptr ? frame : run_bytecode_make_frame(r, p, memory, context);
}

gb_internal void run_bytecode_copy_parameters(RunBytecodeProcedure *p, u8 *memory, u8 **args) {
	for (RunBytecodeParameter param : p->parameters) {
		u8 *source = args != nullptr ? args[param.index] : nullptr;
		if (source != nullptr) memcpy(memory + param.offset, source, param.size);
		else memset(memory + param.offset, 0, param.size);
	}
}

gb_internal __forceinline void run_bytecode_copy_width(u8 *dst, u8 const *src, i32 size) {
	switch (size) {
	case 1: memcpy(dst, src, 1); break;
	case 4: memcpy(dst, src, 4); break;
	case 8: memcpy(dst, src, 8); break;
	case 16: memcpy(dst, src, 16); break;
	default: memmove(dst, src, size); break;
	}
}

gb_internal void run_bytecode_copy_call_parameters(RunBytecodeProcedure *p, u8 *memory, RunBytecodeCall *site, u8 *caller_memory) {
	if (!site->zero_missing_arguments) {
		for (RunBytecodeParameter param : p->parameters) {
			run_bytecode_copy_width(memory+param.offset, caller_memory+site->arguments[param.index], param.size);
		}
		return;
	}
	for (RunBytecodeParameter param : p->parameters) {
		i32 offset = param.index < site->arguments.count ? site->arguments[param.index] : -1;
		if (offset >= 0) memcpy(memory+param.offset, caller_memory+offset, param.size);
		else memset(memory+param.offset, 0, param.size);
	}
}

using RunNativeParseFileFn = bool (*)(void *p, void *file, bool use_default_warn, bool use_default_err);

gb_internal RunNativeParseFileFn run_bytecode_load_native_parser(void) {
	static std::atomic<int> state{0};
	static RunNativeParseFileFn fn = nullptr;
	int s = state.load(std::memory_order_acquire);
	if (s == 2) return fn;
	static BlockingMutex load_mutex;
	MUTEX_GUARD(&load_mutex);
	if (state.load(std::memory_order_relaxed) == 2) return fn;
	String root = build_context.ODIN_ROOT;
	if (root.len > 0) {
		char path[4096];
#if defined(GB_SYSTEM_WINDOWS)
		gb_snprintf(path, sizeof(path), "%.*s\\run_native_parser.dll", LIT(root));
		HMODULE mod = LoadLibraryA(path);
		if (mod != nullptr) {
			fn = cast(RunNativeParseFileFn)GetProcAddress(mod, "odin_run_native_parse_file");
		}
#else
		gb_snprintf(path, sizeof(path), "%.*s/run_native_parser.so", LIT(root));
		void *mod = dlopen(path, RTLD_NOW | RTLD_LOCAL);
		if (mod != nullptr) {
			fn = cast(RunNativeParseFileFn)dlsym(mod, "odin_run_native_parse_file");
		}
#endif
	}
	state.store(2, std::memory_order_release);
	return fn;
}

gb_internal RUN_NOINLINE bool run_bytecode_native_parse_file(RunBytecodeCall *site, u8 *memory) {
	RunNativeParseFileFn fn = run_bytecode_load_native_parser();
	if (fn == nullptr || site->arguments.count < 2 || site->arguments[0] < 0 || site->arguments[1] < 0) return false;
	u8 *p_ptr = *cast(u8 **)(memory + site->arguments[0]);
	u8 *file_ptr = *cast(u8 **)(memory + site->arguments[1]);
	if (p_ptr == nullptr || file_ptr == nullptr) return false;

	Entity *entity = site->decl != nullptr ? site->decl->entity.load() : nullptr;
	if (entity == nullptr || entity->pkg == nullptr || entity->pkg->scope == nullptr) return false;

	TypeProc *pt = &base_type(site->type)->Proc;
	if (pt->params == nullptr || pt->params->Tuple.variables.count < 2) return false;
	Type *p_type = base_type(pt->params->Tuple.variables[0]->type);
	if (!is_type_pointer(p_type)) return false;
	Type *parser_struct = base_type(p_type->Pointer.elem);
	if (!is_type_struct(parser_struct)) return false;

	i64 warn_offset = -1, err_offset = -1;
	for_array(idx, parser_struct->Struct.fields) {
		Entity *field = parser_struct->Struct.fields[idx];
		if (field->token.string == "warn") {
			warn_offset = type_offset_of(parser_struct, idx, nullptr);
		} else if (field->token.string == "err") {
			err_offset = type_offset_of(parser_struct, idx, nullptr);
		}
	}
	if (warn_offset < 0 || err_offset < 0) return false;

	u8 *warn_val = *cast(u8 **)(p_ptr + warn_offset);
	u8 *err_val  = *cast(u8 **)(p_ptr + err_offset);

	Entity *def_warn = scope_lookup_current(entity->pkg->scope, string_interner_insert(str_lit("default_warning_handler")));
	Entity *def_err  = scope_lookup_current(entity->pkg->scope, string_interner_insert(str_lit("default_error_handler")));
	u8 *def_warn_val = (def_warn != nullptr && def_warn->decl_info != nullptr) ? run_procedure_value(def_warn->decl_info) : nullptr;
	u8 *def_err_val  = (def_err  != nullptr && def_err->decl_info  != nullptr) ? run_procedure_value(def_err->decl_info)  : nullptr;

	if (warn_val != nullptr && warn_val != def_warn_val) return false;
	if (err_val  != nullptr && err_val  != def_err_val)  return false;

	bool ok = fn(p_ptr, file_ptr, warn_val != nullptr, err_val != nullptr);
	if (site->result >= 0) {
		*(memory + site->result) = ok ? 1 : 0;
	}
	return true;
}

gb_internal isize run_native_mem_find(u8 const *haystack, isize hlen, u8 const *needle, isize nlen) {
	if (nlen == 0) return 0;
	if (nlen > hlen || haystack == nullptr || needle == nullptr) return -1;
	if (nlen == 1) {
		void const *found = memchr(haystack, needle[0], cast(size_t)hlen);
		return found != nullptr ? cast(isize)(cast(u8 const *)found - haystack) : -1;
	}
#if defined(GB_SYSTEM_LINUX)
	void const *found = memmem(haystack, cast(size_t)hlen, needle, cast(size_t)nlen);
	return found != nullptr ? cast(isize)(cast(u8 const *)found - haystack) : -1;
#else
	u8 first = needle[0];
	isize limit = hlen - nlen;
	for (isize pos = 0; pos <= limit; ) {
		void const *hit = memchr(haystack + pos, first, cast(size_t)(limit - pos + 1));
		if (hit == nullptr) return -1;
		isize off = cast(isize)(cast(u8 const *)hit - haystack);
		if (memcmp(haystack + off + 1, needle + 1, cast(size_t)(nlen - 1)) == 0) return off;
		pos = off + 1;
	}
	return -1;
#endif
}

gb_internal bool run_bytecode_native_strings_contains(RunBytecodeCall *site, u8 *memory) {
	String s = *cast(String *)(memory + site->arguments[0]);
	String sub = *cast(String *)(memory + site->arguments[1]);
	isize idx = run_native_mem_find(s.text, s.len, sub.text, sub.len);
	if (site->result >= 0) *(memory + site->result) = idx >= 0 ? 1 : 0;
	return true;
}

gb_internal bool run_bytecode_native_strings_index(RunBytecodeCall *site, u8 *memory) {
	String s = *cast(String *)(memory + site->arguments[0]);
	String sub = *cast(String *)(memory + site->arguments[1]);
	isize idx = run_native_mem_find(s.text, s.len, sub.text, sub.len);
	if (site->result >= 0) *cast(isize *)(memory + site->result) = idx;
	return true;
}

gb_internal bool run_bytecode_native_strings_index_byte(RunBytecodeCall *site, u8 *memory) {
	String s = *cast(String *)(memory + site->arguments[0]);
	u8 c = *(memory + site->arguments[1]);
	isize idx = -1;
	if (s.len > 0 && s.text != nullptr) {
		void const *found = memchr(s.text, c, cast(size_t)s.len);
		if (found != nullptr) idx = cast(isize)(cast(u8 const *)found - s.text);
	}
	if (site->result >= 0) *cast(isize *)(memory + site->result) = idx;
	return true;
}

gb_internal bool run_bytecode_native_strings_has_prefix(RunBytecodeCall *site, u8 *memory) {
	String s = *cast(String *)(memory + site->arguments[0]);
	String pre = *cast(String *)(memory + site->arguments[1]);
	bool ok = s.len >= pre.len && (pre.len == 0 || memcmp(s.text, pre.text, cast(size_t)pre.len) == 0);
	if (site->result >= 0) *(memory + site->result) = ok ? 1 : 0;
	return true;
}

gb_internal bool run_bytecode_native_strings_has_suffix(RunBytecodeCall *site, u8 *memory) {
	String s = *cast(String *)(memory + site->arguments[0]);
	String suf = *cast(String *)(memory + site->arguments[1]);
	bool ok = s.len >= suf.len && (suf.len == 0 || memcmp(s.text + (s.len - suf.len), suf.text, cast(size_t)suf.len) == 0);
	if (site->result >= 0) *(memory + site->result) = ok ? 1 : 0;
	return true;
}

gb_internal bool run_bytecode_match_native_hook(RunBytecodeCall *site) {
	if (site->callee_offset >= 0 || site->decl == nullptr || build_context.overlay_file.len != 0) return false;
	Entity *entity = site->decl->entity.load();
	if (entity == nullptr || entity->pkg == nullptr) return false;
	String fp = entity->pkg->fullpath;
	if (entity->pkg->name == "odin_parser" && entity->token.string == "parse_file") {
		if ((string_ends_with(fp, str_lit("/core/odin/parser")) || string_ends_with(fp, str_lit("\\core\\odin\\parser"))) &&
		    run_bytecode_load_native_parser() != nullptr) {
			site->native_hook = run_bytecode_native_parse_file;
			return true;
		}
	} else if (entity->pkg->name == "strings" &&
	           (string_ends_with(fp, str_lit("/core/strings")) || string_ends_with(fp, str_lit("\\core\\strings"))) &&
	           site->arguments.count == 2 && site->arguments[0] >= 0 && site->arguments[1] >= 0) {
		String name = entity->token.string;
		if (name == "contains") { site->native_hook = run_bytecode_native_strings_contains; return true; }
		if (name == "index") { site->native_hook = run_bytecode_native_strings_index; return true; }
		if (name == "index_byte") { site->native_hook = run_bytecode_native_strings_index_byte; return true; }
		if (name == "has_prefix") { site->native_hook = run_bytecode_native_strings_has_prefix; return true; }
		if (name == "has_suffix") { site->native_hook = run_bytecode_native_strings_has_suffix; return true; }
	}
	return false;
}

gb_internal RUN_NOINLINE bool run_bytecode_resolve_call(RunBytecodeCall *site, u8 *memory) {
	if (site->callee_offset >= 0) {
		u8 *callee = *cast(u8 **)(memory+site->callee_offset);
		if (callee == nullptr) {
			run_fail(site->node, "#run called a nil procedure");
			return false;
		}
		if (callee != site->callee) {
			site->callee = callee;
			DeclInfo **decl = map_get(&run_shared.procedures, callee);
			site->decl = decl != nullptr ? *decl : nullptr;
			site->procedure = nullptr;
			site->native_hook = nullptr;
		}
	} else if (site->foreign != nullptr && site->callee == nullptr) {
		site->callee = run_foreign_address(site->foreign, site->node);
	}
	if (site->callee == nullptr) {
		run_fail(site->node, "#run called a nil procedure");
		return false;
	}
	if (site->native_hook == nullptr && run_bytecode_match_native_hook(site)) {
		return true;
	}
	if (site->decl != nullptr && site->procedure == nullptr) {
		if (!run_check_body(site->decl, site->node)) return false;
		if (site->decl->proc->proc_info->body == nullptr) {
			run_fail(site->node, "#run cannot call a procedure without a body");
			return false;
		}
		RunBytecodeProcedure *callee = run_bytecode_lower(site->decl);
		if (callee == nullptr) return false;
		site->zero_missing_arguments = false;
		for (RunBytecodeParameter param : callee->parameters) {
			if (param.index >= site->arguments.count || site->arguments[param.index] < 0) {
				site->zero_missing_arguments = true;
				break;
			}
		}
		site->direct_ready = site->callee_offset < 0 && !callee->requires_ast && !callee->building;
		site->procedure = callee;
	}
	return true;
}

gb_internal RunBytecodeCall *run_bytecode_lane_call_site(RunLane *lane, RunBytecodeCall *site) {
	if (RunBytecodeCall **found = map_get(&lane->call_sites, site)) return *found;
	RunBytecodeCall *local = gb_alloc_item(heap_allocator(), RunBytecodeCall);
	*local = *site;
	map_set(&lane->call_sites, site, local);
	return local;
}

gb_internal RUN_NOINLINE u8 **run_bytecode_snapshot_arguments(RunBytecodeCall *site, u8 *memory) {
	RunBytecodeProcedure layout = {};
	TypeProc *type = &base_type(site->type)->Proc;
	u8 **arguments = cast(u8 **)(memory+site->pointers);
	for_array(k, site->arguments) {
		Type *param = type->params->Tuple.variables[k]->type;
		u8 *value = memory+site->snapshot+run_bytecode_slot(&layout, param);
		memcpy(value, memory+site->arguments[k], run_size_of(param));
		arguments[k] = value;
	}
	return arguments;
}

gb_internal RUN_NOINLINE void run_bytecode_call_external(RunBytecodeCall *site, RunFrame *frame, u8 *memory) {
	u8 **arguments = cast(u8 **)(memory+site->pointers);
	if (!site->borrowed_arguments) {
		for_array(k, site->arguments) arguments[k] = site->arguments[k] >= 0 ? memory+site->arguments[k] : nullptr;
	}
	RunBytecodeProcedure *callee = site->procedure;
	if (callee != nullptr) {
		run_call_ast(frame, callee->decl, arguments, memory+site->result, site->node);
	} else {
		Array<Type *> no_types = {};
		Array<u8 *> no_args = {};
		run_call_native(site->callee, &base_type(site->type)->Proc, arguments, no_types, no_args, memory+site->result, site->node);
	}
}

gb_internal __forceinline u8 *run_bytecode_allocate_frame(RunLane *r, RunBytecodeProcedure *p) {
	isize align = p->alignment;
	isize start = (r->stack_used + align-1) & ~(align-1);
	isize end = start + p->size;
	if (r->permanent != 0 || end > r->stack_committed) {
		return run_alloc_uninitialized(r, p->size, align);
	}
	r->stack_used = end;
	return r->stack + start;
}

gb_internal RUN_NOINLINE void run_bytecode_convert_integer(u8 *dst, u8 const *src, u16 format) {
	u32 from_size = format & 31;
	u32 to_size = (format >> 5) & 31;
	u64 low = 0, high = 0;
	memcpy(&low, src, gb_min(from_size, 8u));
	if (from_size == 16) {
		memcpy(&high, src+8, 8);
	} else {
		if (format & (1<<11)) low = run_byte_swap(low, from_size);
		if (format & (1<<10)) {
			u32 shift = (8-from_size)*8;
			low = cast(u64)(cast(i64)(low << shift) >> shift);
			high = cast(u64)(cast(i64)low >> 63);
		}
	}
	if (to_size == 16) memcpy(dst+8, &high, 8);
	if (format & (1<<13)) low = low != 0;
	if (format & (1<<12)) low = run_byte_swap(low, to_size);
	memcpy(dst, &low, gb_min(to_size, 8u));
}

gb_internal RUN_NOINLINE bool run_bytecode_map_next(RunBytecodeMapRange const *range, u8 *memory, u8 *map, u64 *cursor) {
	u64 capacity = *cast(u64 *)(memory+range->capacity);
	u8 **output = cast(u8 **)(memory+range->outputs);
	while (*cursor < capacity) {
		u64 index = (*cursor)++;
		if (run_map_cell(range->type, map, index, &output[0], &output[1])) return true;
	}
	return false;
}

gb_internal RUN_NOINLINE bool run_bytecode_type_assertion(RunBytecodeTypeAssertion const *info, u8 *dst, u8 *data) {
	bool ok = false;
	if (info->any) {
		u64 tag = *cast(u64 *)(data+8);
		data = *cast(u8 **)data;
		ok = data != nullptr && tag == info->tag;
	} else if (info->tag_size == -1) {
		ok = *cast(u8 **)data != nullptr;
	} else if (info->tag_size != 0) {
		u64 tag = 0;
		memcpy(&tag, data+info->tag_offset, info->tag_size);
		ok = tag == info->tag;
	}
	if (!ok && info->ok_size == 0) {
		run_fail(info->node, "#run failed the type assertion %s", expr_to_string(info->node));
		return false;
	}
	if (ok) {
		u8 *src = info->deref_shim ? *cast(u8 **)data : data;
		if (src != nullptr) run_bytecode_copy_width(dst, src, info->value_size);
		else memset(dst, 0, info->value_size);
	} else memset(dst, 0, info->value_size);
	if (info->ok_size != 0) {
		u64 status = ok;
		memcpy(dst+info->ok_offset, &status, info->ok_size);
	}
	return true;
}

template <isize size, bool store>
gb_internal __forceinline bool run_bytecode_checked_copy(RunBytecodeProcedure *p, u8 *memory, RunBytecodeInstruction const &inst) {
	u8 *pointer = *cast(u8 **)(memory+inst.b);
	if (pointer == nullptr) {
		run_fail(cast(Ast *)p->extras[inst.flags], "#run dereferenced nil");
		return false;
	}
	if (store) memcpy(pointer+inst.c, memory+inst.a, size);
	else memcpy(memory+inst.a, pointer+inst.c, size);
	return true;
}

template <typename Source, typename Destination>
gb_internal __forceinline bool run_bytecode_checked_widen(RunBytecodeProcedure *p, u8 *memory, RunBytecodeInstruction const &inst) {
	u8 *pointer = *cast(u8 **)(memory+inst.b);
	if (pointer == nullptr) {
		run_fail(cast(Ast *)p->extras[inst.flags], "#run dereferenced nil");
		return false;
	}
	*cast(Destination *)(memory+inst.a) = *cast(Source *)(pointer+inst.c);
	return true;
}

gb_internal void run_bytecode_execute(RunFrame *caller, RunBytecodeProcedure *p, u8 **args, u8 *dst, Ast *call) {
	RunLane *r = &run_current_lane;
	isize entry_depth = r->depth;
	if (entry_depth >= RUN_MAX_DEPTH) { run_fail(call, "#run called procedures more than %lld deep", cast(long long)RUN_MAX_DEPTH); return; }
	isize mark = r->stack_used;
	u8 *memory = run_bytecode_allocate_frame(r, p);
	RunFrame *frame = nullptr;
	u8 *context = p->has_context ? caller->context : nullptr;
	i32 result = p->result;
	run_bytecode_copy_parameters(p, memory, args);
	r->depth += 1;
	RunBytecodeInstruction const *code = p->code.data;
	RunBytecodeInstruction const *pc = code;
dispatch:
	for (;;) {
		RunBytecodeInstruction const &i = *pc++;
		switch (i.op) {
		case RunBytecode_Copy: memmove((memory+i.a), (memory+i.b), i.c); break;
		case RunBytecode_Zero: memset((memory+i.a), 0, i.b); break;
		case RunBytecode_Constant: memcpy((memory+i.a), p->constants.data+i.c, i.b); break;
		case RunBytecode_ConstantAddress: *cast(u8 **)(memory+i.a) = p->constants.data+i.b; break;
		case RunBytecode_Address: *cast(u8 **)(memory+i.a) = (memory+i.b); break;
		case RunBytecode_Pointer: *cast(u64 *)(memory+i.a) = run_bytecode_inline_operand(i); break;
		case RunBytecode_Load: memmove((memory+i.a), *cast(u8 **)(memory+i.b), i.c); break;
		case RunBytecode_Store: memmove(*cast(u8 **)(memory+i.a), (memory+i.b), i.c); break;
		case RunBytecode_Copy1: memcpy((memory+i.a), (memory+i.b), 1); break;
		case RunBytecode_Copy2: memcpy((memory+i.a), (memory+i.b), 2); break;
		case RunBytecode_Copy4: memcpy((memory+i.a), (memory+i.b), 4); break;
		case RunBytecode_Copy8: memcpy((memory+i.a), (memory+i.b), 8); break;
		case RunBytecode_Copy8Copy8: {
			memcpy((memory+i.a), memory+i.b, 8);
			i32 dst = cast(i16)(cast(u32)i.c >> 16);
			u8 *target = memory+dst;
			memcpy(target, memory+cast(u16)i.c, 8);
			break;
		}
		case RunBytecode_Copy8Copy4: {
			memcpy((memory+i.a), memory+i.b, 8);
			i32 dst = cast(i16)(cast(u32)i.c >> 16);
			u8 *target = memory+dst;
			memcpy(target, memory+cast(u16)i.c, 4);
			break;
		}
		case RunBytecode_Copy4Copy8: {
			memcpy((memory+i.a), memory+i.b, 4);
			i32 dst = cast(i16)(cast(u32)i.c >> 16);
			u8 *target = memory+dst;
			memcpy(target, memory+cast(u16)i.c, 8);
			break;
		}
		case RunBytecode_Copy16: memcpy((memory+i.a), (memory+i.b), 16); break;
		case RunBytecode_Load1: memcpy((memory+i.a), *cast(u8 **)(memory+i.b), 1); break;
		case RunBytecode_LoadByteAt: *cast(u64 *)(memory+i.a) = (*cast(u8 **)(memory+i.b))[*cast(u64 *)(memory+i.c)]; break;
		case RunBytecode_Load2: memcpy((memory+i.a), *cast(u8 **)(memory+i.b), 2); break;
		case RunBytecode_Load4: memcpy((memory+i.a), *cast(u8 **)(memory+i.b), 4); break;
		case RunBytecode_Load8: memcpy((memory+i.a), *cast(u8 **)(memory+i.b), 8); break;
		case RunBytecode_Load16: memcpy((memory+i.a), *cast(u8 **)(memory+i.b), 16); break;
		case RunBytecode_Store1: memcpy(*cast(u8 **)(memory+i.a), (memory+i.b), 1); break;
		case RunBytecode_Store2: memcpy(*cast(u8 **)(memory+i.a), (memory+i.b), 2); break;
		case RunBytecode_Store4: memcpy(*cast(u8 **)(memory+i.a), (memory+i.b), 4); break;
		case RunBytecode_Store8: memcpy(*cast(u8 **)(memory+i.a), (memory+i.b), 8); break;
		case RunBytecode_Store16: memcpy(*cast(u8 **)(memory+i.a), (memory+i.b), 16); break;
		case RunBytecode_AddImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) + cast(u64)i.c; break;
		case RunBytecode_SubImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) - cast(u64)i.c; break;
		case RunBytecode_MulImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) * cast(u64)i.c; break;
		case RunBytecode_AndImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) & cast(u64)i.c; break;
		case RunBytecode_OrImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) | cast(u64)i.c; break;
		case RunBytecode_XorImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) ^ cast(u64)i.c; break;
		case RunBytecode_AndNotImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) & ~ cast(u64)i.c; break;
		case RunBytecode_EqImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) == cast(u64)i.c; break;
		case RunBytecode_JumpEq: if (*cast(u64 *)(memory+i.b) == *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpEqImm: if (*cast(u64 *)(memory+i.b) == cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_NeImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) != cast(u64)i.c; break;
		case RunBytecode_JumpNe: if (*cast(u64 *)(memory+i.b) != *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpNeImm: if (*cast(u64 *)(memory+i.b) != cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_LtUImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) < cast(u64)i.c; break;
		case RunBytecode_JumpLtU: if (*cast(u64 *)(memory+i.b) < *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpLtUImm: if (*cast(u64 *)(memory+i.b) < cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_LeUImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) <= cast(u64)i.c; break;
		case RunBytecode_JumpLeU: if (*cast(u64 *)(memory+i.b) <= *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpLeUImm: if (*cast(u64 *)(memory+i.b) <= cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_GtUImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) > cast(u64)i.c; break;
		case RunBytecode_JumpGtU: if (*cast(u64 *)(memory+i.b) > *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpGtUImm: if (*cast(u64 *)(memory+i.b) > cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_GeUImm: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) >= cast(u64)i.c; break;
		case RunBytecode_JumpGeU: if (*cast(u64 *)(memory+i.b) >= *cast(u64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpGeUImm: if (*cast(u64 *)(memory+i.b) >= cast(u64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_LtIImm: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) < cast(i64)i.c; break;
		case RunBytecode_JumpLtI: if (*cast(i64 *)(memory+i.b) < *cast(i64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpLtIImm: if (*cast(i64 *)(memory+i.b) < cast(i64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_LeIImm: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) <= cast(i64)i.c; break;
		case RunBytecode_JumpLeI: if (*cast(i64 *)(memory+i.b) <= *cast(i64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpLeIImm: if (*cast(i64 *)(memory+i.b) <= cast(i64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_GtIImm: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) > cast(i64)i.c; break;
		case RunBytecode_JumpGtI: if (*cast(i64 *)(memory+i.b) > *cast(i64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpGtIImm: if (*cast(i64 *)(memory+i.b) > cast(i64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_GeIImm: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) >= cast(i64)i.c; break;
		case RunBytecode_JumpGeI: if (*cast(i64 *)(memory+i.b) >= *cast(i64 *)(memory+i.c)) { pc = code+i.a; break; } break;
		case RunBytecode_JumpGeIImm: if (*cast(i64 *)(memory+i.b) >= cast(i64)i.c) { pc = code+i.a; break; } break;
		case RunBytecode_LoadOffset1: memcpy(memory+i.a, *cast(u8 **)(memory+i.b)+i.c, 1); break;
		case RunBytecode_LoadOffset4: memcpy(memory+i.a, *cast(u8 **)(memory+i.b)+i.c, 4); break;
		case RunBytecode_LoadOffset8: memcpy(memory+i.a, *cast(u8 **)(memory+i.b)+i.c, 8); break;
		case RunBytecode_LoadOffset16: memcpy(memory+i.a, *cast(u8 **)(memory+i.b)+i.c, 16); break;
		case RunBytecode_UnlessByte: if (*(memory+i.b) == 0) { pc = code+i.a; break; } break;
		case RunBytecode_IfByte: if (*(memory+i.b) != 0) { pc = code+i.a; break; } break;
		case RunBytecode_IncrementAndJumpIfLessSigned: case RunBytecode_IncrementAndJumpIfLessUnsigned: {
			if (r->failed) goto finished;
			u64 current = ++*cast(u64 *)(memory+i.b);
			u64 end = *cast(u64 *)(memory+i.c);
			if (i.op == RunBytecode_IncrementAndJumpIfLessSigned ? cast(i64)current < cast(i64)end : current < end) { pc = code+i.a; break; }
			break;
		}
		case RunBytecode_DerefLoadPointer:
			*cast(u8 **)(memory+i.a) = *cast(u8 **)*cast(u8 **)(memory+i.b);
			if (*cast(u8 **)(memory+i.a) == nullptr) { run_fail(cast(Ast *)p->extras[i.flags], "#run dereferenced nil"); goto finished; }
			break;
		case RunBytecode_DerefOffset: {
			u8 *pointer = *cast(u8 **)(memory+i.b);
			if (pointer == nullptr) { run_fail(cast(Ast *)p->extras[i.flags], "#run dereferenced nil"); goto finished; }
			*cast(u8 **)(memory+i.a) = pointer+i.c;
			break;
		}
		case RunBytecode_StoreOffset1: memcpy(*cast(u8 **)(memory+i.b)+i.c, memory+i.a, 1); break;
		case RunBytecode_DerefStoreOffset1: if (!run_bytecode_checked_copy<1, true>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefLoadOffset1: if (!run_bytecode_checked_copy<1, false>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefStoreOffset2: if (!run_bytecode_checked_copy<2, true>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefLoadOffset2: if (!run_bytecode_checked_copy<2, false>(p, memory, i)) goto finished; break;
		case RunBytecode_StoreOffset4: memcpy(*cast(u8 **)(memory+i.b)+i.c, memory+i.a, 4); break;
		case RunBytecode_DerefStoreOffset4: if (!run_bytecode_checked_copy<4, true>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefLoadOffset4: if (!run_bytecode_checked_copy<4, false>(p, memory, i)) goto finished; break;
		case RunBytecode_StoreOffset8: memcpy(*cast(u8 **)(memory+i.b)+i.c, memory+i.a, 8); break;
		case RunBytecode_DerefStoreOffset8: if (!run_bytecode_checked_copy<8, true>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefLoadOffset8: if (!run_bytecode_checked_copy<8, false>(p, memory, i)) goto finished; break;
		case RunBytecode_StoreOffset16: memcpy(*cast(u8 **)(memory+i.b)+i.c, memory+i.a, 16); break;
		case RunBytecode_DerefStoreOffset16: if (!run_bytecode_checked_copy<16, true>(p, memory, i)) goto finished; break;
		case RunBytecode_DerefLoadOffset16: if (!run_bytecode_checked_copy<16, false>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenU8: *cast(u64 *)(memory+i.a) = *cast(u8 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenU8: if (!run_bytecode_checked_widen<u8, u64>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenI8: *cast(i64 *)(memory+i.a) = *cast(i8 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenI8: if (!run_bytecode_checked_widen<i8, i64>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenU16: *cast(u64 *)(memory+i.a) = *cast(u16 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenU16: if (!run_bytecode_checked_widen<u16, u64>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenI16: *cast(i64 *)(memory+i.a) = *cast(i16 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenI16: if (!run_bytecode_checked_widen<i16, i64>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenU32: *cast(u64 *)(memory+i.a) = *cast(u32 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenU32: if (!run_bytecode_checked_widen<u32, u64>(p, memory, i)) goto finished; break;
		case RunBytecode_LoadWidenI32: *cast(i64 *)(memory+i.a) = *cast(i32 *)(*cast(u8 **)(memory+i.b)+i.c); break;
		case RunBytecode_DerefWidenI32: if (!run_bytecode_checked_widen<i32, i64>(p, memory, i)) goto finished; break;
		case RunBytecode_MemMove: {
			i64 size = *cast(i64 *)(memory+i.c);
			if (size > 0) memmove(*cast(u8 **)(memory+i.a), *cast(u8 **)(memory+i.b), size);
			break;
		}
		case RunBytecode_MemZero: {
			i64 size = *cast(i64 *)(memory+i.b);
			if (size > 0) memset(*cast(u8 **)(memory+i.a), 0, size);
			break;
		}
		case RunBytecode_OverflowAdd: {
			u64 x = *cast(u64 *)(memory+i.b), y = *cast(u64 *)(memory+i.c);
			u64 sum = x+y;
			u32 bits = i.flags & 127;
			bool overflow;
			if (i.flags & 128) {
				overflow = (((x ^ sum) & (y ^ sum)) & (1ull << (bits-1))) != 0;
			} else {
				overflow = bits == 64 ? sum < x : (sum >> bits) != 0;
			}
			memcpy(memory+i.a, &sum, bits/8);
			*(memory+i.a+(i.flags >> 8)) = overflow;
			break;
		}
		case RunBytecode_MinMax: {
			u64 x = *cast(u64 *)(memory+i.b), y = *cast(u64 *)(memory+i.c);
			bool less = (i.flags & 2) ? cast(i64)x < cast(i64)y : x < y;
			*cast(u64 *)(memory+i.a) = less != ((i.flags & 1) != 0) ? x : y;
			break;
		}
		case RunBytecode_SplatByte16:
			_mm_storeu_si128(cast(__m128i *)(memory+i.a), _mm_set1_epi8(cast(char)*(memory+i.b)));
			break;
		case RunBytecode_SimdEqByte16: {
			__m128i x = _mm_loadu_si128(cast(__m128i const *)(memory+i.b));
			__m128i y = _mm_loadu_si128(cast(__m128i const *)(memory+i.c));
			_mm_storeu_si128(cast(__m128i *)(memory+i.a), _mm_cmpeq_epi8(x, y));
			break;
		}
		case RunBytecode_SimdOrByte16: {
			__m128i lanes = _mm_loadu_si128(cast(__m128i const *)(memory+i.b));
			lanes = _mm_or_si128(lanes, _mm_srli_si128(lanes, 8));
			lanes = _mm_or_si128(lanes, _mm_srli_si128(lanes, 4));
			lanes = _mm_or_si128(lanes, _mm_srli_si128(lanes, 2));
			lanes = _mm_or_si128(lanes, _mm_srli_si128(lanes, 1));
			*(memory+i.a) = cast(u8)_mm_cvtsi128_si32(lanes);
			break;
		}
		case RunBytecode_SimdMinByte16: {
			__m128i lanes = _mm_loadu_si128(cast(__m128i const *)(memory+i.b));
			lanes = _mm_min_epu8(lanes, _mm_srli_si128(lanes, 8));
			lanes = _mm_min_epu8(lanes, _mm_srli_si128(lanes, 4));
			lanes = _mm_min_epu8(lanes, _mm_srli_si128(lanes, 2));
			lanes = _mm_min_epu8(lanes, _mm_srli_si128(lanes, 1));
			*(memory+i.a) = cast(u8)_mm_cvtsi128_si32(lanes);
			break;
		}
		case RunBytecode_SimdSelectByte16: {
			__m128i cond = _mm_loadu_si128(cast(__m128i const *)(memory+i.b));
			__m128i no_mask = _mm_cmpeq_epi8(cond, _mm_setzero_si128());
			__m128i yes = _mm_loadu_si128(cast(__m128i const *)(memory+i.c));
			__m128i no = _mm_loadu_si128(cast(__m128i const *)(memory+p->extras[i.flags]));
			__m128i selected = _mm_or_si128(_mm_andnot_si128(no_mask, yes), _mm_and_si128(no_mask, no));
			_mm_storeu_si128(cast(__m128i *)(memory+i.a), selected);
			break;
		}
		case RunBytecode_BitInZero: {
			u64 bit = *cast(u64 *)(memory+i.b);
			*cast(u64 *)(memory+i.a) = bit < i.flags && ((memory+i.c)[bit/8] & (1u << (bit%8))) != 0;
			break;
		}
		case RunBytecode_BitIn: case RunBytecode_BitNotIn: {
			u64 format = p->extras[i.flags];
			u64 bit = *cast(u64 *)(memory+i.b) - cast(u64)(cast(i64)format >> 8);
			bool found = bit < (format & 255) && ((memory+i.c)[bit/8] & (1u << (bit%8))) != 0;
			*cast(u64 *)(memory+i.a) = found != (i.op == RunBytecode_BitNotIn);
			break;
		}
		case RunBytecode_UnionPointer: {
			RunBytecodeUnionPointer const *info = cast(RunBytecodeUnionPointer *)p->extras[i.flags];
			u8 *output = memory+i.a;
			u64 pointer = *cast(u64 *)(memory+i.b);
			memset(output, 0, info->size);
			if (!info->shared_nil || pointer != 0) {
				memcpy(output, &pointer, 8);
				memcpy(output + info->tag_offset, &info->tag, info->tag_size);
			}
			break;
		}
		case RunBytecode_IntegerConvert:
			run_bytecode_convert_integer(memory+i.a, memory+i.b, i.flags);
			break;
		case RunBytecode_PromotedPointer: {
			u8 *pointer = *cast(u8 **)(memory+i.b);
			if (pointer != nullptr) {
				pointer += i.c;
				if (i.flags != 0) memcpy(&pointer, pointer, sizeof(pointer));
			}
			*cast(u8 **)(memory+i.a) = pointer;
			break;
		}
		case RunBytecode_TypeAssertion:
			if (!run_bytecode_type_assertion(cast(RunBytecodeTypeAssertion *)p->extras[i.flags], memory+i.a, *cast(u8 **)(memory+i.b))) goto finished;
			break;
		case RunBytecode_IndexByte: {
			u8 *data = *cast(u8 **)(memory+i.b);
			isize count = *cast(isize *)(memory+i.b+8);
			void *match = count > 0 ? memchr(data, *(memory+i.c), count) : nullptr;
			*cast(isize *)(memory+i.a) = match != nullptr ? cast(u8 *)match-data : -1;
			break;
		}
		case RunBytecode_KeywordHash: {
			String source = run_string(memory+i.b);
			u32 hash = 0x811c9dc5;
			for (isize at = 0; at < source.len; at += 1) hash = (hash ^ source.text[at]) * 0x01000193;
			*cast(u32 *)(memory+i.a) = hash;
			break;
		}
		case RunBytecode_Offset: *cast(u8 **)(memory+i.a) = *cast(u8 **)(memory+i.b) + i.c; break;
		case RunBytecode_Deref:
			*cast(u8 **)(memory+i.a) = *cast(u8 **)(memory+i.b);
			if (*cast(u8 **)(memory+i.a) == nullptr) { run_fail(cast(Ast *)p->extras[i.flags], "#run dereferenced nil"); goto finished; }
			break;
		case RunBytecode_Index: case RunBytecode_IndexLoad1: case RunBytecode_IndexLoad2: case RunBytecode_IndexLoad4: case RunBytecode_IndexLoad8:
		case RunBytecode_IndexWidenU8: {
			RunBytecodeIndex *info = cast(RunBytecodeIndex *)p->extras[i.flags];
			u8 *base = info->frame_base ? memory+i.b : *cast(u8 **)(memory+i.b);
			i64 index = cast(i64)(*cast(u64 *)(memory+i.c) - cast(u64)info->minimum);
			i64 count = info->count >= 0 ? info->count : info->checked ? *cast(i64 *)(base+8) : 0;
			if (info->checked && (index < 0 || index >= count)) { run_fail(info->node, "#run indexed out of range: %lld is not in 0..<%lld", cast(long long)index, cast(long long)count); goto finished; }
			u8 *pointer = (info->indirect ? *cast(u8 **)base : base) + cast(isize)(cast(u64)index*cast(u64)info->size);
			switch (i.op) {
			case RunBytecode_Index: *cast(u8 **)(memory+i.a) = pointer; break;
			case RunBytecode_IndexLoad1: memcpy(memory+i.a, pointer, 1); break;
			case RunBytecode_IndexLoad2: memcpy(memory+i.a, pointer, 2); break;
			case RunBytecode_IndexLoad4: memcpy(memory+i.a, pointer, 4); break;
			case RunBytecode_IndexLoad8: memcpy(memory+i.a, pointer, 8); break;
			case RunBytecode_IndexWidenU8: *cast(u64 *)(memory+i.a) = *pointer; break;
			default: __assume(0);
			}
			break;
		}
		case RunBytecode_Slice: {
			RunBytecodeSlice const *info = cast(RunBytecodeSlice *)p->extras[i.flags];
			u8 *base = *cast(u8 **)(memory+i.b);
			u8 *data = info->indirect ? *cast(u8 **)base : base;
			i64 low = info->low >= 0 ? *cast(i64 *)(memory+info->low) : 0;
			*cast(u8 **)(memory+i.a) = data + cast(isize)(cast(u64)low*cast(u64)info->size);
			if (info->multi_pointer && info->high < 0) break;
			i64 count = info->count >= 0 ? info->count : info->multi_pointer ? 0 : *cast(i64 *)(base+8);
			i64 high = info->high >= 0 ? *cast(i64 *)(memory+info->high) : count;
			if (info->multi_pointer) {
				if (low > high) {
					run_fail(info->node, "#run sliced out of range: %lld..<%lld", cast(long long)low, cast(long long)high);
					goto finished;
				}
			} else if (low < 0 || low > high || (high > count && info->checked)) {
				run_fail(info->node, "#run sliced out of range: %lld..<%lld of %lld", cast(long long)low, cast(long long)high, cast(long long)count);
				goto finished;
			}
			*cast(isize *)((memory+i.a)+8) = cast(isize)(cast(u64)high - cast(u64)low);
			break;
		}
		case RunBytecode_U8: *cast(u64 *)(memory+i.a) = *cast(u8 *)(memory+i.b); break;
		case RunBytecode_I8: *cast(i64 *)(memory+i.a) = *cast(i8 *)(memory+i.b); break;
		case RunBytecode_U16: *cast(u64 *)(memory+i.a) = *cast(u16 *)(memory+i.b); break;
		case RunBytecode_I16: *cast(i64 *)(memory+i.a) = *cast(i16 *)(memory+i.b); break;
		case RunBytecode_U32: *cast(u64 *)(memory+i.a) = *cast(u32 *)(memory+i.b); break;
		case RunBytecode_I32: *cast(i64 *)(memory+i.a) = *cast(i32 *)(memory+i.b); break;
		case RunBytecode_Add: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) + *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Sub: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) - *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Mul: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) * *cast(u64 *)(memory+i.c); break;
		case RunBytecode_And: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) & *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Or: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) | *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Xor: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) ^ *cast(u64 *)(memory+i.c); break;
		case RunBytecode_AndNot: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) & ~*cast(u64 *)(memory+i.c); break;
		case RunBytecode_Shl: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.c) >= i.flags ? 0 : *cast(u64 *)(memory+i.b) << *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Shr: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.c) >= i.flags ? 0 : *cast(u64 *)(memory+i.b) >> *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Sar: *cast(i64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) >> (*cast(u64 *)(memory+i.c) >= i.flags ? 63 : *cast(u64 *)(memory+i.c)); break;
		case RunBytecode_QuoU: case RunBytecode_QuoI: case RunBytecode_ModU: case RunBytecode_ModI: {
			u64 x = *cast(u64 *)(memory+i.b), y = *cast(u64 *)(memory+i.c);
			if (y == 0) { run_fail(cast(Ast *)p->extras[i.flags], "#run divided by zero"); goto finished; }
			if (i.op == RunBytecode_QuoU) *cast(u64 *)(memory+i.a) = x/y;
			else if (i.op == RunBytecode_ModU) *cast(u64 *)(memory+i.a) = x%y;
			else if (cast(i64)y == -1) *cast(u64 *)(memory+i.a) = i.op == RunBytecode_QuoI ? 0-x : 0;
			else if (i.op == RunBytecode_QuoI) *cast(i64 *)(memory+i.a) = cast(i64)x / cast(i64)y;
			else *cast(i64 *)(memory+i.a) = cast(i64)x % cast(i64)y;
			break;
		}
		case RunBytecode_Eq: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) == *cast(u64 *)(memory+i.c); break;
		case RunBytecode_Ne: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) != *cast(u64 *)(memory+i.c); break;
		case RunBytecode_LtU: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) < *cast(u64 *)(memory+i.c); break;
		case RunBytecode_LeU: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) <= *cast(u64 *)(memory+i.c); break;
		case RunBytecode_GtU: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) > *cast(u64 *)(memory+i.c); break;
		case RunBytecode_GeU: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) >= *cast(u64 *)(memory+i.c); break;
		case RunBytecode_LtI: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) < *cast(i64 *)(memory+i.c); break;
		case RunBytecode_LeI: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) <= *cast(i64 *)(memory+i.c); break;
		case RunBytecode_GtI: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) > *cast(i64 *)(memory+i.c); break;
		case RunBytecode_GeI: *cast(u64 *)(memory+i.a) = *cast(i64 *)(memory+i.b) >= *cast(i64 *)(memory+i.c); break;
		case RunBytecode_Not: *cast(u64 *)(memory+i.a) = *cast(u64 *)(memory+i.b) == 0; break;
		case RunBytecode_Jump: pc = code+i.a; break;
		case RunBytecode_Unless: if (*cast(u64 *)(memory+i.b) == 0) { pc = code+i.a; break; } break;
		case RunBytecode_If: if (*cast(u64 *)(memory+i.b) != 0) { pc = code+i.a; break; } break;
		case RunBytecode_Back: if (r->failed) goto finished; pc = code+i.a; break;
		case RunBytecode_TokenizerReadAscii: case RunBytecode_TokenizerAdvanceAscii: {
			if (r->failed) goto finished;
			bool read = i.op == RunBytecode_TokenizerReadAscii;
			if (r->depth >= RUN_MAX_DEPTH-!read || (read && *cast(i64 *)(memory+i.flags) != 0)) break;
			u8 *tokenizer = *cast(u8 **)(memory+i.b);
			if (tokenizer == nullptr) break;
			i32 const *offsets = run_bytecode_tokenizer_layout.offsets;
			String source = run_string(tokenizer+offsets[RunBytecodeTokenizer_Source]);
			i64 &read_offset = *cast(i64 *)(tokenizer+offsets[RunBytecodeTokenizer_ReadOffset]);
			if (source.text == nullptr || read_offset < 0 || read_offset >= source.len) break;
			u8 const *next = source.text+read_offset;
			// The advance path writes tokenizer state before reading the byte.
			if (!read && cast(uintptr)next-cast(uintptr)tokenizer < cast(u32)run_bytecode_tokenizer_layout.size) break;
			u8 byte = *next;
			if (byte == 0 || byte >= 0x80) break;
			if (read) {
				*cast(i32 *)(memory+i.c) = byte;
				*cast(i64 *)(memory+i.c+8) = 1;
			} else {
				*cast(i64 *)(tokenizer+offsets[RunBytecodeTokenizer_Offset]) = read_offset;
				i32 &ch = *cast(i32 *)(tokenizer+offsets[RunBytecodeTokenizer_Character]);
				if (ch == '\n') {
					*cast(i64 *)(tokenizer+offsets[RunBytecodeTokenizer_LineOffset]) = read_offset;
					u64 &lines = *cast(u64 *)(tokenizer+offsets[RunBytecodeTokenizer_LineCount]);
					lines += 1;
				}
				read_offset += 1;
				ch = byte;
			}
			pc = code+i.a;
			break;
		}
		case RunBytecode_Return: result = i.a; goto finished;
		case RunBytecode_Lane: {
			u8 *a = p->parameters.count > 0 ? memory+p->parameters[0].offset : nullptr;
			u8 *b = p->parameters.count > 1 ? memory+p->parameters[1].offset : nullptr;
			u8 *c = p->parameters.count > 2 ? memory+p->parameters[2].offset : nullptr;
			run_lane_builtin(cast(RunLaneBuiltin)i.b, context, a, b, c, memory+i.a, call);
			goto finished;
		}
		case RunBytecode_IsNil: *cast(u64 *)(memory+i.a) = run_is_nil(cast(Type *)p->extras[i.flags], (memory+i.b)); break;
		case RunBytecode_StringEqual: {
			String x = run_string((memory+i.b)), y = run_string((memory+i.c));
			bool equal = x.len == y.len && (x.len == 0 || x.text == y.text || memcmp(x.text, y.text, x.len*(i.flags & 3)) == 0);
			*cast(u64 *)(memory+i.a) = equal != ((i.flags & 4) != 0);
			break;
		}
		case RunBytecode_EvaluateExpression:
			(frame = run_bytecode_get_frame(r, frame, p, memory, context))->state_flags = i.flags; r->node = cast(Ast *)run_bytecode_inline_operand(i);
			run_evaluate(frame, cast(Ast *)run_bytecode_inline_operand(i), (memory+i.a));
			if ((r->failed || (frame != nullptr && frame->pending != RunFlow_Next))) goto finished;
			break;
		case RunBytecode_EvaluateAddress:
			(frame = run_bytecode_get_frame(r, frame, p, memory, context))->state_flags = i.flags; r->node = cast(Ast *)p->extras[i.c];
			*cast(u8 **)(memory+i.a) = i.b ? run_lvalue_address(frame, cast(Ast *)p->extras[i.c]) : run_address(frame, cast(Ast *)p->extras[i.c]);
			if ((r->failed || (frame != nullptr && frame->pending != RunFlow_Next))) goto finished;
			break;
		case RunBytecode_Global: {
			RunBytecodeGlobal *global = cast(RunBytecodeGlobal *)run_bytecode_inline_operand(i);
			u8 *address = global->address;
			if (address == nullptr) {
				address = run_global(global->entity, global->node);
				if (r->group == nullptr && global->entity->Variable.thread_local_model.len == 0) {
					global->address = address;
				}
			}
			if ((r->failed || (frame != nullptr && frame->pending != RunFlow_Next))) goto finished;
			*cast(u8 **)(memory+i.a) = address;
			break;
		}
		case RunBytecode_StaticDeclaration:
			(frame = run_bytecode_get_frame(r, frame, p, memory, context))->state_flags = i.flags;
			run_value_declaration(frame, cast(Ast *)run_bytecode_inline_operand(i));
			if ((r->failed || (frame != nullptr && frame->pending != RunFlow_Next))) goto finished;
			break;
		case RunBytecode_BitRangeWide: {
			RunBytecodeBitRange const *range = cast(RunBytecodeBitRange *)p->extras[i.flags];
			u8 *bits = memory+i.b;
			u64 &cursor = *cast(u64 *)(memory+i.c);
			bool found = false;
			while (cursor < range->bits) {
				u64 bit = range->reverse ? range->bits-1-cursor : cursor;
				cursor += 1;
				if ((bits[bit/8] & (1u << (bit%8))) == 0) continue;
				*cast(u64 *)(memory+range->output) = bit + cast(u64)range->lower;
				found = true;
				break;
			}
			if (!found) { pc = code+i.a; break; }
			break;
		}
		case RunBytecode_NextBitReverse: {
			u64 bits = *cast(u64 *)(memory+i.b);
			unsigned long index;
			_BitScanReverse64(&index, bits);
			*cast(u64 *)(memory+i.a) = index+p->extras[i.flags];
			*cast(u64 *)(memory+i.b) = bits ^ (1ull << index);
			break;
		}
		case RunBytecode_NextBit: {
			u64 bits = *cast(u64 *)(memory+i.b);
			unsigned long index;
			_BitScanForward64(&index, bits);
			*cast(u64 *)(memory+i.a) = index+p->extras[i.flags];
			*cast(u64 *)(memory+i.b) = bits & (bits-1);
			break;
		}
		case RunBytecode_Convert: case RunBytecode_Arithmetic: case RunBytecode_Compare: {
			RunBytecodeOperation *h = cast(RunBytecodeOperation *)p->extras[i.flags];
			r->node = h->node;
			if (i.op == RunBytecode_Convert) run_convert((frame = run_bytecode_get_frame(r, frame, p, memory, context)), h->to, (memory+i.a), h->from, (memory+i.b), h->node);
			else if (i.op == RunBytecode_Arithmetic) run_arithmetic(h->token, h->to, (memory+i.b), h->from, (memory+i.c), (memory+i.a), h->node);
			else *cast(u64 *)(memory+i.a) = run_compare(h->token, h->to, (memory+i.b), (memory+i.c), h->node);
			if ((r->failed || (frame != nullptr && frame->pending != RunFlow_Next))) goto finished;
			break;
		}
		case RunBytecode_Default: run_default_argument((frame = run_bytecode_get_frame(r, frame, p, memory, context)), cast(Entity *)run_bytecode_inline_operand(i), p->type, call, (memory+i.a)); break;
		case RunBytecode_Call: {
			RunBytecodeCall *site = cast(RunBytecodeCall *)run_bytecode_inline_operand(i);
			if (site->owner_indirect != nullptr) {
				site = r->group != nullptr ? run_bytecode_lane_call_site(r, site) : site->owner_indirect;
			} else if (!site->direct_ready && r->group != nullptr &&
			           (site->callee == nullptr || (site->decl != nullptr && site->procedure == nullptr))) {
				site = run_bytecode_lane_call_site(r, site);
			}
			r->node = site->node;
			if (site->native_hook != nullptr && site->native_hook(site, memory)) {
				break;
			}
			Entity *deferred = nullptr;
			u8 **argument_snapshot = nullptr;
			if (!site->direct_ready) {
				if (site->borrowed_arguments) argument_snapshot = run_bytecode_snapshot_arguments(site, memory);
				if (!run_bytecode_resolve_call(site, memory)) goto finished;
				if (site->native_hook != nullptr) {
					if (site->native_hook(site, memory)) {
						break;
					}
					if (site->procedure == nullptr && !run_bytecode_resolve_call(site, memory)) goto finished;
				}
				if (site->callee_offset >= 0 && site->decl != nullptr) {
					Entity *entity = site->decl->entity.load();
					if (entity != nullptr && entity_has_deferred_procedure(entity)) deferred = entity;
				}
				if (site->procedure == nullptr || site->procedure->requires_ast || site->procedure->building) {
					if (site->procedure != nullptr) frame = run_bytecode_get_frame(r, frame, p, memory, context);
					run_bytecode_call_external(site, frame, memory);
					if (r->failed || (frame != nullptr && frame->pending != RunFlow_Next)) goto finished;
					if (deferred != nullptr) {
						frame = run_bytecode_get_frame(r, frame, p, memory, context);
						run_defer_procedure(frame, deferred, &base_type(site->type)->Proc, cast(u8 **)(memory+site->pointers),
						                    run_type_of(site->node), memory+site->result, site->node);
						if (r->failed) goto finished;
					}
					break;
				}
				if (deferred != nullptr) {
					u8 **arguments = cast(u8 **)(memory+site->pointers);
					for_array(k, site->arguments) arguments[k] = site->arguments[k] >= 0 ? memory+site->arguments[k] : nullptr;
				}
			}
			if (r->depth >= RUN_MAX_DEPTH) {
				run_fail(site->node, "#run called procedures more than %lld deep", cast(long long)RUN_MAX_DEPTH);
				goto finished;
			}
			RunBytecodeProcedure *callee = site->procedure;
			isize callee_mark = r->stack_used;
			u8 *callee_memory = run_bytecode_allocate_frame(r, callee);
			if (argument_snapshot != nullptr) run_bytecode_copy_parameters(callee, callee_memory, argument_snapshot);
			else run_bytecode_copy_call_parameters(callee, callee_memory, site, memory);
			r->bytecode_resume[r->depth-1] = {pc, p, memory, context, frame, dst, call, mark,
			                            deferred != nullptr ? site : nullptr, deferred};
			r->depth += 1;
			context = callee->has_context ? (frame != nullptr ? frame->context : context) : nullptr;
			dst = memory+site->result;
			call = site->node;
			mark = callee_mark;
			p = callee;
			memory = callee_memory;
			pc = code = p->code.data;
			result = p->result;
			frame = nullptr;
			break;
		}
		case RunBytecode_DeferCall: {
			RunBytecodeCall *site = cast(RunBytecodeCall *)run_bytecode_inline_operand(i);
			u8 **arguments = cast(u8 **)(memory+site->pointers);
			for_array(k, site->arguments) arguments[k] = site->arguments[k] >= 0 ? memory+site->arguments[k] : nullptr;
			run_defer_procedure((frame = run_bytecode_get_frame(r, frame, p, memory, context)), site->deferred_entity,
			                    &base_type(site->type)->Proc, arguments, run_type_of(site->node), memory+site->result, site->node);
			if (r->failed) goto finished;
			break;
		}
		case RunBytecode_MapBegin: {
			u64 data = **cast(u64 **)(memory+i.b);
			*cast(u64 *)(memory+i.a) = data != 0 ? 1ull << (data & 63) : 0;
			break;
		}
		case RunBytecode_MapNext: {
			RunBytecodeMapRange const *range = cast(RunBytecodeMapRange *)p->extras[i.flags];
			u8 *map = *cast(u8 **)(memory+i.b);
			if (!run_bytecode_map_next(range, memory, map, cast(u64 *)(memory+i.c))) { pc = code+i.a; break; }
			break;
		}
		case RunBytecode_SoaCount:
			*cast(i64 *)(memory+i.a) = run_soa_count(cast(Type *)p->extras[i.flags], *cast(u8 **)(memory+i.b));
			break;
		case RunBytecode_SoaLoad: {
			RunBytecodeOperation *info = cast(RunBytecodeOperation *)p->extras[i.flags];
			if (!run_soa_gather(info->to, *cast(u8 **)(memory+i.b), *cast(i64 *)(memory+i.c), memory+i.a, info->node)) goto finished;
			break;
		}
		case RunBytecode_AssignStatement: {
			RunBytecodeOperation *info = cast(RunBytecodeOperation *)p->extras[i.c];
			(frame = run_bytecode_get_frame(r, frame, p, memory, context))->state_flags = i.flags;
			run_assign(frame, info->node, info->from, memory+i.a);
			if (r->failed || frame->pending != RunFlow_Next) goto finished;
			break;
		}
		case RunBytecode_DeferCount: *cast(isize *)(memory+i.a) = (frame != nullptr ? frame->defers.count : 0); break;
		case RunBytecode_DrainDefers:
			if ((frame != nullptr ? frame->defers.count : 0) > *cast(isize *)(memory+i.a) && run_defers(frame, *cast(isize *)(memory+i.a), RunFlow_Next) == RunFlow_Error) goto finished;
			break;
		case RunBytecode_Mark: *cast(isize *)(memory+i.a) = r->stack_used; break;
		case RunBytecode_Release: r->stack_used = *cast(isize *)(memory+i.a); break;
		case RunBytecode_Scope: {
			RunBytecodeScope *scope = cast(RunBytecodeScope *)(memory+i.a);
			if (frame != nullptr) {
				*scope = {frame->context, frame->defers.count, frame->context_owned};
				if (i.b != 0) frame->context_owned = false;
			} else {
				*scope = {context, 0, false};
			}
			break;
		}
		case RunBytecode_Unscope: {
			RunBytecodeScope *scope = cast(RunBytecodeScope *)(memory+i.a);
			if (frame != nullptr) {
				if (frame->defers.count > scope->deferred_calls && run_defers(frame, scope->deferred_calls, RunFlow_Next) == RunFlow_Error) goto finished;
				if (i.b != 0) {
					frame->context = scope->context;
					frame->context_owned = scope->owned;
				}
			}
			break;
		}
		case RunBytecode_Sequence: {
			u8 *sequence = *cast(u8 **)(memory+i.b);
			*cast(isize *)(memory+i.c) = *cast(isize *)(sequence+8);
			*cast(u8 **)(memory+i.a) = *cast(u8 **)sequence;
			break;
		}
		case RunBytecode_DecodeUtf8Reverse: case RunBytecode_DecodeUtf16Reverse: {
			u8 *data = *cast(u8 **)(memory+i.b);
			i64 &cursor = *cast(i64 *)(memory+i.c);
			cursor -= run_decode_range_rune(data, cursor, i.op == RunBytecode_DecodeUtf16Reverse, true, cast(Rune *)(memory+i.a));
			break;
		}
		case RunBytecode_DecodeUtf16: {
			u64 operands = p->extras[i.flags];
			i32 count = cast(i32)operands, width = cast(i32)(operands >> 32);
			i64 index = *cast(i64 *)(memory+i.c);
			u8 *data = *cast(u8 **)(memory+i.b);
			*cast(isize *)(memory+width) = run_decode_range_rune(data+index*2, *cast(i64 *)(memory+count)-index,
			                                                   true, false, cast(Rune *)(memory+i.a));
			break;
		}
		case RunBytecode_DecodeUtf8: {
			i32 count = cast(i32)p->extras[i.flags], width = cast(i32)(p->extras[i.flags] >> 32);
			i64 index = *cast(i64 *)(memory+i.c);
			isize n = utf8_decode(*cast(u8 **)(memory+i.b)+index, *cast(i64 *)(memory+count)-index, cast(Rune *)(memory+i.a));
			if (n <= 0) { n = 1; *cast(Rune *)(memory+i.a) = GB_RUNE_INVALID; }
			*cast(isize *)(memory+width) = n;
			break;
		}
		case RunBytecode_Reference: *cast(u8 **)(memory+i.a) = *cast(u8 **)(memory+i.b); break;
		case RunBytecode_Switch: {
			RunBytecodeSwitch *table = cast(RunBytecodeSwitch *)run_bytecode_inline_operand(i);
			u64 value = *cast(u64 *)(memory+i.a) ^ (table->sign ? 1ull<<63 : 0);
			if (table->dense.count > 0) {
				u64 index = value - table->first;
				i32 target = index < cast(u64)table->dense.count ? table->dense[cast(isize)index] : table->otherwise;
				pc = code+target;
				break;
			}
			isize low = 0, high = table->cases.count;
			i32 target = table->otherwise;
			while (low < high) {
				isize middle = low+(high-low)/2;
				RunBytecodeSwitchCase const &item = table->cases[middle];
				if (value < item.low) high = middle;
				else if (value > item.high) low = middle+1;
				else { target = item.target; break; }
			}
			pc = code+target;
			break;
		}
		default: __assume(0);

		}
	}

finished:
	if (frame != nullptr && frame->defers.count > 0) run_defers(frame, 0, RunFlow_Next);
	if (frame != nullptr && frame->defers.data != nullptr) array_free(&frame->defers);
	if (!r->failed && dst != nullptr && p->result_size > 0) run_bytecode_copy_width(dst, memory+result, p->result_size);
	r->stack_used = mark;
	r->depth -= 1;
	if (r->depth == entry_depth) return;

	RunBytecodeResume const &resume = r->bytecode_resume[r->depth-1];
	pc = resume.pc;
	p = resume.procedure;
	code = p->code.data;
	memory = resume.memory;
	context = resume.context;
	frame = resume.frame;
	dst = resume.destination;
	call = resume.call;
	mark = resume.mark;
	result = p->result;
	if (r->failed || (frame != nullptr && frame->pending != RunFlow_Next)) goto finished;
	if (resume.deferred_site != nullptr) {
		RunBytecodeCall *site = resume.deferred_site;
		run_defer_procedure((frame = run_bytecode_get_frame(r, frame, p, memory, context)), resume.deferred_entity,
		                    &base_type(site->type)->Proc, cast(u8 **)(memory+site->pointers),
		                    run_type_of(site->node), memory+site->result, site->node);
		if (r->failed) goto finished;
	}
	goto dispatch;
}

gb_internal bool run_bytecode_call(RunFrame *f, DeclInfo *decl, u8 **args, u8 *dst, Ast *call) {
	if (build_context.internal_run_ast) return false;
	if (!run_bytecode_initialized) {
		run_bytecode_initialized = true;
		map_init(&run_bytecode_procedures);
	}
	RunBytecodeProcedure *p = run_bytecode_lower(decl);
	if (p == nullptr) return true;
	if (p->requires_ast || p->building) return false;
	run_bytecode_execute(f, p, args, dst, call);
	return true;
}
