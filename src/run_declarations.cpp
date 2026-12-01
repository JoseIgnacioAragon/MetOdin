enum RunAttributeValueKind : u8 {
	RunAttributeValue_None,
	RunAttributeValue_Identifier,
	RunAttributeValue_String,
	RunAttributeValue_Expression,
};

enum RunParameterTypeKind : u8 {
	RunParameterType_Other,
	RunParameterType_Identifier,
	RunParameterType_Selector,
	RunParameterType_PointerIdentifier,
	RunParameterType_PointerSelector,
};

enum RunWhenBranch : u8 {
	RunWhen_None,
	RunWhen_Then,
	RunWhen_Else,
};

struct RunProcedureAttribute {
	String name, value;
	RunAttributeValueKind value_kind;
};

struct RunProcedureParameter {
	String name, type_expression, type_name;
	RunParameterTypeKind type_kind;
	bool has_default, has_flags;
};

struct RunProcedureDeclaration {
	String name, file;
	i32 line, column;
	Slice<RunProcedureAttribute> attributes;
	Slice<RunProcedureParameter> parameters;
	Slice<String> results;
	String when_condition, when_condition_name;
	i32 when_depth;
	RunWhenBranch when_branch;
	bool when_has_else, single_value, is_mutable, has_body, is_generic;
};

struct RunPackageDeclarations {
	String name;
	Slice<RunProcedureDeclaration> procedures;
};

gb_internal String run_declaration_expression(Ast *expression, gbAllocator allocator) {
	if (expression == nullptr) return {};
	if (expression->kind == Ast_Ident || expression->kind == Ast_BasicLit) {
		return ast_token(expression).string;
	}
	gbString text = expr_to_string(expression, allocator);
	return make_string(cast(u8 *)text, gb_string_length(text));
}

gb_internal String run_declaration_identifier(Ast *expression) {
	if (expression != nullptr && expression->kind == Ast_Ident) {
		return expression->Ident.token.string;
	}
	return {};
}

gb_internal void run_collect_declarations(Array<RunProcedureDeclaration> *records, AstFile *file,
	Slice<Ast *> statements, Slice<String> attribute_names, Ast *condition = nullptr, i32 depth = 0,
	RunWhenBranch branch = RunWhen_None, bool has_else = false) {
	gbAllocator allocator = records->allocator;
	for (Ast *statement : statements) {
		if (statement->kind == Ast_WhenStmt) {
			AstWhenStmt &when = statement->WhenStmt;
			run_collect_declarations(records, file, when.body->BlockStmt.stmts, attribute_names,
			                         when.cond, depth+1, RunWhen_Then, when.else_stmt != nullptr);
			if (when.else_stmt != nullptr) {
				Slice<Ast *> alternative = {&when.else_stmt, 1};
				if (when.else_stmt->kind == Ast_BlockStmt) alternative = when.else_stmt->BlockStmt.stmts;
				run_collect_declarations(records, file, alternative, attribute_names, when.cond, depth+1, RunWhen_Else, true);
			}
			continue;
		}
		if (statement->kind != Ast_ValueDecl) continue;
		AstValueDecl &declaration = statement->ValueDecl;
		if (declaration.attributes.count == 0 || declaration.names.count == 0) continue;

		Ast *procedure = nullptr;
		for (Ast *value : declaration.values) {
			if (value->kind == Ast_ProcLit) {
				procedure = value;
				break;
			}
		}
		isize attribute_count = 0;
		bool include = attribute_names.count == 0 && procedure != nullptr;
		for (Ast *attribute : declaration.attributes) {
			for (Ast *element : attribute->Attribute.elems) {
				Ast *name = element->kind == Ast_FieldValue ? element->FieldValue.field : element;
				if (name->kind != Ast_Ident) continue;
				attribute_count += 1;
				if (!include) for (String required : attribute_names) {
					if (name->Ident.token.string == required) {
						include = true;
						break;
					}
				}
			}
		}
		if (!include || attribute_count == 0) continue;

		RunProcedureDeclaration record = {};
		Token token = ast_token(declaration.names[0]);
		record.name = run_declaration_identifier(declaration.names[0]);
		record.file = file->fullpath;
		record.line = token.pos.line;
		record.column = token.pos.column;
		record.single_value = declaration.names.count == 1 && declaration.values.count == 1;
		record.is_mutable = declaration.is_mutable;
		record.when_depth = depth;
		record.when_branch = branch;
		record.when_has_else = has_else;
		record.when_condition = run_declaration_expression(condition, allocator);
		Ast *condition_name = condition;
		if (condition != nullptr && condition->kind == Ast_SelectorExpr) condition_name = condition->SelectorExpr.selector;
		record.when_condition_name = run_declaration_identifier(condition_name);

		record.attributes = slice_make<RunProcedureAttribute>(allocator, attribute_count);
		isize attribute_index = 0;
		for (Ast *attribute : declaration.attributes) {
			for (Ast *element : attribute->Attribute.elems) {
				Ast *name = element;
				Ast *value = nullptr;
				if (element->kind == Ast_FieldValue) {
					name = element->FieldValue.field;
					value = element->FieldValue.value;
				}
				if (name->kind != Ast_Ident) continue;
				RunProcedureAttribute &result = record.attributes[attribute_index++];
				result.name = name->Ident.token.string;
				result.value = run_declaration_expression(value, allocator);
				if (value != nullptr) {
					result.value_kind = RunAttributeValue_Expression;
					if (value->kind == Ast_Ident) result.value_kind = RunAttributeValue_Identifier;
					if (value->kind == Ast_BasicLit && value->BasicLit.token.kind == Token_String) {
						result.value_kind = RunAttributeValue_String;
					}
				}
			}
		}

		if (procedure != nullptr) {
			AstProcType &type = procedure->ProcLit.type->ProcType;
			record.has_body = procedure->ProcLit.body != nullptr;
			record.is_generic = type.generic;
			if (type.params != nullptr) {
				Slice<Ast *> fields = type.params->FieldList.list;
				isize parameter_count = 0;
				for (Ast *field : fields) parameter_count += field->Field.names.count;
				record.parameters = slice_make<RunProcedureParameter>(allocator, parameter_count);
				isize parameter_index = 0;
				for (Ast *node : fields) {
					AstField &field = node->Field;
					RunProcedureParameter parameter = {};
					parameter.type_expression = run_declaration_expression(field.type, allocator);
					parameter.has_default = field.default_value != nullptr;
					parameter.has_flags = field.flags != 0;
					Ast *type_expression = field.type;
					bool pointer = type_expression != nullptr && type_expression->kind == Ast_PointerType;
					if (pointer) type_expression = type_expression->PointerType.type;
					if (type_expression != nullptr && type_expression->kind == Ast_Ident) {
						parameter.type_name = type_expression->Ident.token.string;
						parameter.type_kind = pointer ? RunParameterType_PointerIdentifier : RunParameterType_Identifier;
					} else if (type_expression != nullptr && type_expression->kind == Ast_SelectorExpr) {
						parameter.type_name = run_declaration_identifier(type_expression->SelectorExpr.selector);
						parameter.type_kind = pointer ? RunParameterType_PointerSelector : RunParameterType_Selector;
					}
					for (Ast *name : field.names) {
						parameter.name = run_declaration_expression(name, allocator);
						record.parameters[parameter_index++] = parameter;
					}
				}
			}
			if (type.results != nullptr) {
				Slice<Ast *> fields = type.results->FieldList.list;
				isize result_count = 0;
				for (Ast *field : fields) result_count += gb_max(field->Field.names.count, cast(isize)1);
				record.results = slice_make<String>(allocator, result_count);
				isize result_index = 0;
				for (Ast *field : fields) {
					String result = run_declaration_expression(field->Field.type, allocator);
					for (isize i = 0; i < gb_max(field->Field.names.count, cast(isize)1); i++) {
						record.results[result_index++] = result;
					}
				}
			}
		}
		array_add(records, record);
	}
}

gb_internal String run_declaration_directory(String path) {
	while (path.len > 0 && path[path.len-1] == '/') path.len -= 1;
	return path;
}

gb_internal void run_package_declarations(String directory, Slice<String> attribute_names, u8 *destination, Ast *at) {
	if (run_current_lane.group != nullptr) {
		run_fail(at, "#run package_declarations must run before starting lanes");
		return;
	}
	String path = run_declaration_directory(path_to_full_path(temporary_allocator(), directory));
	for (AstPackage *package : global_checker_ptr.load()->parser->packages) {
		if (package->is_single_file || !str_eq_ignore_case(run_declaration_directory(package->fullpath), path)) continue;
		Array<RunProcedureDeclaration> records = array_make<RunProcedureDeclaration>(permanent_allocator());
		for (AstFile *file : package->files) {
			run_collect_declarations(&records, file, file->decls, attribute_names);
		}
		RunPackageDeclarations result = {package->name, slice_from_array(records)};
		gb_memcopy(destination, &result, gb_size_of(result));
		return;
	}
	run_fail(at, "#run package_declarations: no parsed package at '%.*s'", LIT(directory));
}
