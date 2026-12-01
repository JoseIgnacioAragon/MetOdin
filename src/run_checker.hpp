// `#run` and `#insert` within the checker, see run.cpp
gb_internal void run_begin_checking(void);
gb_internal bool run_has_directives(void);
gb_internal void run_apply_untyped(Checker *c, UntypedExprInfoMap *untyped);
gb_internal bool run_check_call(CheckerContext *c, Operand *o, Ast *call, Type *type_hint, String name);
gb_internal bool run_check_statement(CheckerContext *c, Ast *node, u32 flags);
gb_internal bool run_check_file_directive(CheckerContext *c, Ast *expr);
gb_internal Slice<Ast *> run_expand_fields(CheckerContext *c, Slice<Ast *> const &fields, bool is_enum);
gb_internal void run_insert_declarations(Checker *c, bool *entities_in_order);
gb_internal bool run_defers_body(ProcInfo *pi);
gb_internal void run_check_deferred_bodies(Checker *c);

gb_internal void run_check_file_directives(Checker *c);
struct GlobalGroupGraph;
gb_internal void run_check_global_groups(Checker *c, GlobalGroupGraph *g);
gb_internal Slice<Ast *> run_expand_struct_fields(CheckerContext *c, Slice<Ast *> const &fields, isize *min_field_count);
struct TypeStruct;
gb_global Type *t_type_info_field_attribute;
gb_internal void run_init_field_attribute_type(Checker *c);
gb_internal void run_set_field_attributes(TypeStruct *info, isize capacity, isize i, Slice<FieldAttribute> attributes);
gb_internal void run_set_enum_attributes(Type *enum_type, isize capacity, isize i, Slice<FieldAttribute> attributes);
gb_internal bool run_struct_attributes_identical(Type *x, Type *y);
gb_internal bool run_enum_attributes_identical(Type *x, Type *y);
struct SemanticsWriter;
gb_internal bool run_sw_annotated_struct_field(SemanticsWriter *w, Type *type, isize field_index);
gb_internal void run_sw_attribute(SemanticsWriter *w, String name, String value);

// Only expression inserts have an expression here. Statement and field inserts keep their list.
gb_internal gb_inline Ast *run_inserted_expr(Ast *expr) {
	if (run_has_directives() && expr != nullptr && expr->kind == Ast_CallExpr &&
	    expr->CallExpr.run_code_is_expr) {
		return expr->CallExpr.run_code[0];
	}
	return nullptr;
}

gb_internal gb_inline Ast *run_unparen_expr(Ast *expr) {
	expr = unparen_expr(expr);
	while (Ast *inserted = run_inserted_expr(expr)) {
		expr = unparen_expr(inserted);
	}
	return expr;
}

template <typename Visit>
gb_internal bool run_visit_statement(Ast *expr, Visit visit) {
	RunDirectiveKind kind = run_directive_kind(expr);
	if (kind == RunDirective_None) {
		return false;
	}
	if (kind == RunDirective_Insert) {
		for (Ast *stmt : unparen_expr(expr)->CallExpr.run_code) {
			visit(stmt);
		}
	}
	return true;
}

struct TypeWriter;
gb_internal void run_write_canonical_field_attributes(TypeWriter *w, Slice<FieldAttribute> attributes);

struct ParameterValue;
struct TypeProc;
gb_internal String caller_expression_text(ParameterValue const &param_value, TypeProc *procedure_type, Ast *call_expression);
