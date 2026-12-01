// `#insert expr` among struct fields, with the separator after it, each a field without names whose type is the
// directive, see `run_expand_fields`
gb_internal void parse_field_inserts(AstFile *f, Array<Ast *> *params) {
	while (f->curr_token.kind == Token_Hash) {
		Token name = peek_token(f);
		if (name.kind != Token_Ident || name.string != "insert") {
			return;
		}
		Token hash = expect_token(f, Token_Hash);
		expect_token(f, Token_Ident);
		Ast *insert = parse_run_site(f, hash, name);
		Array<Ast *> no_names = {};
		array_add(params, ast_field(f, no_names, insert, nullptr, 0, {}, nullptr, nullptr));
		if (f->curr_token.kind != Token_CloseBrace && f->curr_token.kind != Token_EOF && !allow_field_separator(f)) {
			return;
		}
	}
}

gb_internal void run_capture_field_attribute(AstFile *f, Array<FieldAttribute> *attributes, Token name, Token value_start) {
	FieldAttribute attribute = {name.string, {}};
	if (value_start.kind != Token_Invalid) {
		Token last = f->prev_token;
		uintptr start = cast(uintptr)value_start.string.text;
		uintptr end = cast(uintptr)last.string.text + last.string.len;
		if (start < cast(uintptr)f->tokenizer.start || end > cast(uintptr)f->tokenizer.end || end <= start) {
			syntax_error(value_start, "Expected a value for the field attribute '%.*s'", LIT(attribute.name));
		} else {
			attribute.value = make_string(value_start.string.text, end-start);
		}
	}
	array_add(attributes, attribute);
}

gb_internal Slice<FieldAttribute> run_parse_field_attributes(AstFile *f, Slice<FieldAttribute> existing, bool skip_newline) {
	if (f->curr_token.kind != Token_At) {
		return existing;
	}
	auto attributes = array_make<FieldAttribute>(ast_allocator(f), existing.count, existing.count + 4);
	if (existing.count > 0) {
		gb_memmove(attributes.data, existing.data, existing.count * gb_size_of(FieldAttribute));
	}
	while (f->curr_token.kind == Token_At) {
		Token at = expect_token(f, Token_At);
		parse_attribute_elements(f, at, Token_OpenParen, Token_CloseParen, &attributes, skip_newline);
	}
	return slice_from_array(attributes);
}

gb_internal Slice<FieldAttribute> run_parse_field_prefix(AstFile *f, Array<Ast *> *params) {
	parse_field_inserts(f, params);
	return run_parse_field_attributes(f, {}, true);
}

gb_internal Slice<FieldAttribute> run_parse_field_postfix(AstFile *f, Slice<FieldAttribute> existing) {
	return run_parse_field_attributes(f, existing, false);
}

gb_internal Slice<FieldAttribute> run_parse_field_after_comma(AstFile *f, i32 comma_line, Slice<FieldAttribute> existing, CommentGroup **line_comment) {
	if (f->prev_token.kind != Token_Comma ||
	    f->curr_token.kind != Token_At ||
	    f->curr_token.pos.line != comma_line) {
		return existing;
	}
	auto attributes = array_make<FieldAttribute>(ast_allocator(f), existing.count, existing.count + 4);
	if (existing.count > 0) {
		gb_memmove(attributes.data, existing.data, existing.count * gb_size_of(FieldAttribute));
	}
	i32 attr_line = comma_line;
	while (f->curr_token.kind == Token_At && f->curr_token.pos.line == attr_line) {
		Token at = expect_token(f, Token_At);
		parse_attribute_elements(f, at, Token_OpenParen, Token_CloseParen, &attributes, false);
		attr_line = f->prev_token.pos.line;
	}
	if (line_comment != nullptr && *line_comment == nullptr) {
		*line_comment = consume_line_comment(f);
	}
	skip_possible_newline(f);
	return slice_from_array(attributes);
}
