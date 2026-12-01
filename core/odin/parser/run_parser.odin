package odin_parser

import "core:odin/ast"
import "core:odin/tokenizer"

@(private)
parse_run_directive :: proc(p: ^Parser, hash, name: tokenizer.Token) -> ^ast.Call_Expr {
	directive := ast.new(ast.Basic_Directive, hash.pos, end_pos(name))
	directive.tok = hash
	directive.name = name.text
	argument := parse_expr(p, false)
	ce := ast.new(ast.Call_Expr, directive.pos, argument)
	ce.expr = directive
	ce.open = argument.pos
	ce.args = make([]^ast.Expr, 1)
	ce.args[0] = argument
	ce.close = argument.end
	return ce
}

@(private)
parse_run_statement :: proc(p: ^Parser, hash, name: tokenizer.Token) -> ^ast.Stmt {
	ce := parse_run_directive(p, hash, name)
	es := ast.new(ast.Expr_Stmt, ce.pos, ce)
	es.expr = ce
	return es
}

@(private)
parse_struct_field_prefix :: proc(p: ^Parser, fields: ^[dynamic]^ast.Field, follow: tokenizer.Token_Kind) -> []^ast.Attribute {
	for p.curr_tok.kind == .Hash {
		name := peek_token(p)
		if name.kind != .Ident || name.text != "insert" { break }
		hash := advance_token(p)
		advance_token(p)
		insert := parse_run_directive(p, hash, name)
		append(fields, new_ast_field(nil, insert, nil))
		if p.curr_tok.kind == follow || p.curr_tok.kind == .EOF { return nil }
		if allow_token(p, .Comma) { continue }
		separator := p.curr_tok
		if !allow_token(p, .Semicolon) { return nil }
		if !tokenizer.is_newline(separator) {
			error(p, separator.pos, "expected a comma, got a semicolon")
		}
	}
	attributes: [dynamic]^ast.Attribute
	for p.curr_tok.kind == .At {
		tok := advance_token(p)
		attribute, _ := parse_attribute_elements(p, tok, .Open_Paren, .Close_Paren)
		append(&attributes, attribute)
	}
	return attributes[:]
}

@(private)
parse_field_postfix :: proc(p: ^Parser, existing: []^ast.Attribute = nil) -> []^ast.Attribute {
	if p.curr_tok.kind != .At {
		return existing
	}
	attributes: [dynamic]^ast.Attribute
	if len(existing) > 0 {
		append(&attributes, ..existing)
	}
	for p.curr_tok.kind == .At {
		tok := advance_token(p)
		attr, _ := parse_attribute_elements(p, tok, .Open_Paren, .Close_Paren, false)
		append(&attributes, attr)
	}
	return attributes[:]
}

@(private)
parse_field_after_comma :: proc(p: ^Parser, comma_line: int, existing: []^ast.Attribute = nil) -> []^ast.Attribute {
	if p.prev_tok.kind == .Comma && p.curr_tok.kind == .At && p.curr_tok.pos.line == comma_line {
		res := parse_field_postfix(p, existing)
		skip_possible_newline(p)
		return res
	}
	return existing
}

@(private)
parse_enum_field_list :: proc(p: ^Parser) -> (fields: []^ast.Expr, attributes: [][]^ast.Attribute) {
	elems: [dynamic]^ast.Expr
	attrs: [dynamic][]^ast.Attribute
	any_attrs := false

	for p.curr_tok.kind != .Close_Brace && p.curr_tok.kind != .EOF && !is_unclosed_list_end(p, .Close_Brace) {
		if p.curr_tok.kind == .Hash {
			name := peek_token(p)
			if name.kind == .Ident && name.text == "insert" {
				hash := advance_token(p)
				advance_token(p)
				insert := parse_run_directive(p, hash, name)
				append(&elems, insert)
				append(&attrs, nil)
				if p.curr_tok.kind == .Close_Brace || p.curr_tok.kind == .EOF {
					break
				}
				if allow_token(p, .Comma) {
					continue
				}
				separator := p.curr_tok
				if !allow_token(p, .Semicolon) {
					break
				}
				if !tokenizer.is_newline(separator) {
					error(p, separator.pos, "expected a comma, got a semicolon")
				}
				continue
			}
		}

		field_attrs: []^ast.Attribute
		if p.curr_tok.kind == .At {
			prefix_attrs: [dynamic]^ast.Attribute
			for p.curr_tok.kind == .At {
				tok := advance_token(p)
				attr, _ := parse_attribute_elements(p, tok, .Open_Paren, .Close_Paren, true)
				append(&prefix_attrs, attr)
			}
			field_attrs = prefix_attrs[:]
		}

		elem := parse_value(p)
		if p.curr_tok.kind == .Eq {
			eq := expect_token(p, .Eq)
			value := parse_value(p)

			fv := ast.new(ast.Field_Value, elem.pos, value)
			fv.field = elem
			fv.sep   = eq.pos
			fv.value = value

			elem = fv
		}

		field_attrs = parse_field_postfix(p, field_attrs)

		comma_line := p.curr_tok.pos.line
		has_comma := allow_token(p, .Comma)
		if has_comma {
			field_attrs = parse_field_after_comma(p, comma_line, field_attrs)
		}

		if len(field_attrs) > 0 {
			any_attrs = true
		}
		append(&elems, elem)
		append(&attrs, field_attrs)

		if !has_comma {
			break
		}
	}

	if !any_attrs {
		delete(attrs)
		return elems[:], nil
	}
	return elems[:], attrs[:]
}

