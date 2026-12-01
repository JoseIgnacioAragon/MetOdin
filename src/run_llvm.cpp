gb_internal lbValue run_build_directive_expr(lbProcedure *p, Ast *expr, lbValue *sret_dst) {
	GB_ASSERT(expr->CallExpr.run_code.count == 1);
	Ast *generated = expr->CallExpr.run_code[0];
	LLVMMetadataRef previous_location = nullptr;
	bool set_location = p->debug_info != nullptr && run_insert_sources_enabled() &&
	                    ast_token(generated).pos.file_id != generated->file_id;
	if (set_location) {
		previous_location = LLVMGetCurrentDebugLocation2(p->builder);
		LLVMSetCurrentDebugLocation2(p->builder, lb_debug_location_from_ast(p, generated));
	}
	defer (if (set_location) LLVMSetCurrentDebugLocation2(p->builder, previous_location));
	if (sret_dst != nullptr) {
		Ast *call = run_unparen_expr(generated);
		GB_ASSERT(call->kind == Ast_CallExpr);
		return lb_build_call_expr(p, call, sret_dst);
	}
	return lb_build_expr(p, generated);
}


gb_internal LLVMValueRef run_emit_field_attributes(lbModule *m, Type *metadata_pointer, Slice<FieldAttribute> const *field_attributes, isize count) {
	TEMPORARY_ALLOCATOR_GUARD();
	Type *slice_type = base_type(metadata_pointer)->MultiPointer.elem;
	LLVMTypeRef llvm_slice_type = lb_type(m, slice_type);
	LLVMTypeRef llvm_attribute_type = lb_type(m, t_type_info_field_attribute);
	Type *attribute_pointer = alloc_type_multi_pointer(t_type_info_field_attribute);
	LLVMValueRef *slices = gb_alloc_array(temporary_allocator(), LLVMValueRef, count);
	for (isize i = 0; i < count; i++) {
		Slice<FieldAttribute> attributes = field_attributes[i];
		if (attributes.count == 0) {
			slices[i] = LLVMConstNull(llvm_slice_type);
			continue;
		}
		LLVMValueRef *values = gb_alloc_array(temporary_allocator(), LLVMValueRef, attributes.count);
		for_array(j, attributes) {
			LLVMValueRef fields[2] = {
				lb_const_string(m, attributes[j].name).value,
				lb_const_string(m, attributes[j].value).value,
			};
			values[j] = llvm_const_named_struct(m, t_type_info_field_attribute, fields, gb_count_of(fields));
		}
		LLVMValueRef array = LLVMAddGlobal(m->mod, llvm_array_type(llvm_attribute_type, attributes.count), "");
		LLVMSetInitializer(array, llvm_const_array(m, llvm_attribute_type, values, attributes.count));
		lb_make_global_private_const(array);
		lb_set_odin_rtti_section(array);
		lbValue data = {};
		data.value = LLVMConstPointerCast(array, lb_type(m, attribute_pointer));
		data.type  = attribute_pointer;
		slices[i] = llvm_const_slice(m, data, lb_const_int(m, t_int, attributes.count));
	}

	LLVMValueRef array = LLVMAddGlobal(m->mod, llvm_array_type(llvm_slice_type, count), "");
	LLVMSetInitializer(array, llvm_const_array(m, llvm_slice_type, slices, count));
	lb_make_global_private_const(array);
	lb_set_odin_rtti_section(array);
	return LLVMConstPointerCast(array, lb_type(m, metadata_pointer));
}

gb_internal LLVMValueRef run_emit_struct_field_attributes(lbModule *m, Type *type) {
	TypeStruct const &info = type->Struct;
	return run_emit_field_attributes(m, get_struct_field_type(t_type_info_struct, 12), info.attributes, info.fields.count);
}

gb_internal LLVMValueRef run_emit_enum_field_attributes(lbModule *m, Type *type) {
	return run_emit_field_attributes(m, get_struct_field_type(t_type_info_enum, 4), type->Enum.attributes, type->Enum.fields.count);
}
