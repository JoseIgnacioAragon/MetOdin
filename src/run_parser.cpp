gb_internal Ast *parse_expr(AstFile *f, bool lhs);
gb_internal void expect_semicolon(AstFile *f);
gb_internal Ast *ast_basic_directive(AstFile *f, Token token, Token name);
gb_internal Ast *unparen_expr(Ast *node);
gb_internal Slice<FieldAttribute> run_parse_field_prefix(AstFile *f, Array<Ast *> *params);
gb_internal Slice<FieldAttribute> run_parse_field_attributes(AstFile *f, Slice<FieldAttribute> existing, bool skip_newline);
gb_internal Slice<FieldAttribute> run_parse_field_postfix(AstFile *f, Slice<FieldAttribute> existing);
gb_internal Slice<FieldAttribute> run_parse_field_after_comma(AstFile *f, i32 comma_line, Slice<FieldAttribute> existing, CommentGroup **line_comment = nullptr);
gb_internal void run_capture_field_attribute(AstFile *f, Array<FieldAttribute> *attributes, Token name, Token value_start);
gb_internal Ast *ast_call_expr(AstFile *f, Ast *proc, Array<Ast *> const &args, Token open, Token close, Token tailing);
gb_internal Ast *ast_expr_stmt(AstFile *f, Ast *expr);
gb_internal AstFile *run_insert_source_from_id(i32 file_id);

enum RunDirectiveKind : u8 {
	RunDirective_None,
	RunDirective_Run,
	RunDirective_Insert,
};

gb_global std::atomic<bool> run_source_has_directives;

gb_internal bool run_parse_custom_attribute_tag(String text, Token const &token) {
	String prefix = str_lit("custom-attribute");
	if (!string_starts_with(text, prefix) ||
	    (text.len > prefix.len && !rune_is_whitespace(text[prefix.len]))) {
		return false;
	}

	// File parsers add names concurrently. The checker reads the set after parsing.
	static BlockingMutex custom_attributes_mutex;
	MUTEX_GUARD(&custom_attributes_mutex);

	String remaining = substring(text, prefix.len, text.len);
	for (;;) {
		StringPartition part = string_partition(remaining, str_lit(","));
		String name = string_trim_whitespace(part.head);
		bool valid = name.len > 0;
		for (isize offset = 0; valid && offset < name.len;) {
			Rune rune = 0;
			isize width = utf8_decode(name.text + offset, name.len - offset, &rune);
			valid = offset == 0 ? rune_is_letter(rune) : rune_is_letter_or_digit(rune);
			offset += width;
		}
		if (!valid) {
			syntax_error(token, "Expected an attribute identifier in '#+custom-attribute', got '%.*s'", LIT(name));
			return true;
		}

		string_set_add(&build_context.custom_attributes, name);
		if (part.match.len == 0) {
			return true;
		}
		remaining = part.tail;
	}
}

gb_internal gb_inline bool run_has_field_prefix(AstFile *f) {
	return f->curr_token.kind == Token_Hash || f->curr_token.kind == Token_At;
}

struct RunParserState {
	isize body_sites;
	isize global_sites;
	TokenPos origin;
	AstFile *insert_owner;
	bool keep_final_newline;
};

gb_internal gb_inline isize run_site_count(AstFile *f, bool in_body) {
	if (f->run_parser == nullptr) {
		return 0;
	}
	return in_body ? f->run_parser->body_sites : f->run_parser->global_sites;
}

gb_internal void run_generated_token(AstFile *f, Token *token) {
	if (!f->run_parser->keep_final_newline && token->kind == Token_Semicolon &&
	    token->string == "\n" && f->tokenizer.curr_rune == GB_RUNE_EOF) {
		tokenizer_get_token(&f->tokenizer, token);
	}
	if (f->tokenizer.diagnostic_position != nullptr) {
		token->pos = *f->tokenizer.diagnostic_position;
	}
}

gb_internal RunDirectiveKind run_directive_kind(Ast *expr) {
	expr = unparen_expr(expr);
	if (expr == nullptr || expr->kind != Ast_CallExpr || expr->CallExpr.proc->kind != Ast_BasicDirective) {
		return RunDirective_None;
	}
	String name = expr->CallExpr.proc->BasicDirective.name.string;
	if (name == "run") {
		return RunDirective_Run;
	}
	if (name == "insert") {
		return RunDirective_Insert;
	}
	return RunDirective_None;
}

gb_internal gb_inline bool run_is_directive(String name) {
	return name == "run" || name == "insert";
}

gb_internal Ast *parse_run_site(AstFile *f, Token hash, Token name) {
	Token first = f->curr_token;
	Ast *expr = parse_expr(f, false);
	Token last = f->prev_token;
	if (f->run_parser == nullptr) {
		f->run_parser = permanent_alloc_item<RunParserState>();
		run_source_has_directives.store(true, std::memory_order_relaxed);
	}
	if (f->curr_proc != nullptr) {
		f->run_parser->body_sites += 1;
	} else {
		f->run_parser->global_sites += 1;
	}
	auto args = array_make<Ast *>(ast_allocator(f), 1, 1);
	args[0] = expr;
	return ast_call_expr(f, ast_basic_directive(f, hash, name), args, first, last, {});
}

gb_internal Ast *parse_run_statement(AstFile *f, Token hash, Token name) {
	Ast *directive = parse_run_site(f, hash, name);
	expect_semicolon(f);
	return ast_expr_stmt(f, directive);
}
