#+custom-attribute name, key, saved, hashed, published
package test_internal

import "base:runtime"
import "core:fmt"
import "core:log"
import "core:odin/ast"
import "core:odin/parser"
import "core:odin/tokenizer"
import "core:testing"

@(private = "file")
Postfix_Attr_Enum :: enum {
	Config_Entry @(name = "configure"),
	Get_Param = 18 @(name = "param"),
	Set_Variable, @(name = "set")
	Entry,
	Tail @(name = "tail")
}

@(private = "file")
Postfix_Attr_Plain_Enum :: enum {
	Alpha,
	Beta,
}

@(private = "file")
Postfix_Attr_Struct :: struct {
	body_type: int @(saved, hashed),
	tagged:    int `fmt:"v"` @(published),
	vel:       f32, @(saved)
	@(hashed)
	pre:       bool,
	plain:     u32,
}

@(private = "file")
verify_postfix_attr_type_info :: proc() -> bool {
	enum_ti, enum_ok := runtime.type_info_base(type_info_of(Postfix_Attr_Enum)).variant.(^runtime.Type_Info_Enum)
	if !enum_ok || len(enum_ti.names) != 5 || len(enum_ti.values) != 5 || enum_ti.attributes == nil {
		return false
	}
	eattrs := enum_ti.attributes[:len(enum_ti.names)]
	if enum_ti.names[0] != "Config_Entry" || enum_ti.values[0] != 0 || len(eattrs[0]) != 1 { return false }
	if eattrs[0][0].name != "name" || eattrs[0][0].value != "\"configure\"" { return false }

	if enum_ti.names[1] != "Get_Param" || enum_ti.values[1] != 18 || len(eattrs[1]) != 1 { return false }
	if eattrs[1][0].name != "name" || eattrs[1][0].value != "\"param\"" { return false }

	if enum_ti.names[2] != "Set_Variable" || enum_ti.values[2] != 19 || len(eattrs[2]) != 1 { return false }
	if eattrs[2][0].name != "name" || eattrs[2][0].value != "\"set\"" { return false }

	if enum_ti.names[3] != "Entry" || enum_ti.values[3] != 20 || len(eattrs[3]) != 0 { return false }

	if enum_ti.names[4] != "Tail" || enum_ti.values[4] != 21 || len(eattrs[4]) != 1 { return false }
	if eattrs[4][0].name != "name" || eattrs[4][0].value != "\"tail\"" { return false }

	plain_enum_ti, plain_enum_ok := runtime.type_info_base(type_info_of(Postfix_Attr_Plain_Enum)).variant.(^runtime.Type_Info_Enum)
	if !plain_enum_ok || len(plain_enum_ti.names) != 2 || plain_enum_ti.attributes != nil {
		return false
	}

	struct_ti, struct_ok := runtime.type_info_base(type_info_of(Postfix_Attr_Struct)).variant.(^runtime.Type_Info_Struct)
	if !struct_ok || struct_ti.field_count != 5 || struct_ti.attributes == nil {
		return false
	}
	sattrs := struct_ti.attributes[:struct_ti.field_count]
	if struct_ti.names[0] != "body_type" || len(sattrs[0]) != 2 { return false }
	if sattrs[0][0].name != "saved" || sattrs[0][0].value != "" { return false }
	if sattrs[0][1].name != "hashed" || sattrs[0][1].value != "" { return false }

	if struct_ti.names[1] != "tagged" || struct_ti.tags[1] != "fmt:\"v\"" || len(sattrs[1]) != 1 { return false }
	if sattrs[1][0].name != "published" || sattrs[1][0].value != "" { return false }

	if struct_ti.names[2] != "vel" || len(sattrs[2]) != 1 { return false }
	if sattrs[2][0].name != "saved" || sattrs[2][0].value != "" { return false }

	if struct_ti.names[3] != "pre" || len(sattrs[3]) != 1 { return false }
	if sattrs[3][0].name != "hashed" || sattrs[3][0].value != "" { return false }

	if struct_ti.names[4] != "plain" || len(sattrs[4]) != 0 { return false }

	return true
}

#assert(#run verify_postfix_attr_type_info())

@(test)
test_postfix_attributes_type_info :: proc(t: ^testing.T) {
	testing.expect(t, verify_postfix_attr_type_info(), "postfix attribute type info mismatch at runtime")

	enum_ti := runtime.type_info_base(type_info_of(Postfix_Attr_Enum)).variant.(^runtime.Type_Info_Enum)
	testing.expect_value(t, len(enum_ti.names), 5)
	testing.expect(t, enum_ti.attributes != nil, "enum attributes should be non-nil")
	if enum_ti.attributes != nil {
		eattrs := enum_ti.attributes[:len(enum_ti.names)]
		testing.expect_value(t, len(eattrs[0]), 1)
		testing.expect_value(t, eattrs[0][0].name, "name")
		testing.expect_value(t, eattrs[0][0].value, "\"configure\"")

		testing.expect_value(t, enum_ti.values[1], runtime.Type_Info_Enum_Value(18))
		testing.expect_value(t, len(eattrs[1]), 1)
		testing.expect_value(t, eattrs[1][0].name, "name")
		testing.expect_value(t, eattrs[1][0].value, "\"param\"")

		testing.expect_value(t, len(eattrs[2]), 1)
		testing.expect_value(t, eattrs[2][0].name, "name")
		testing.expect_value(t, eattrs[2][0].value, "\"set\"")

		testing.expect_value(t, len(eattrs[3]), 0)

		testing.expect_value(t, len(eattrs[4]), 1)
		testing.expect_value(t, eattrs[4][0].name, "name")
		testing.expect_value(t, eattrs[4][0].value, "\"tail\"")
	}

	plain_enum_ti := runtime.type_info_base(type_info_of(Postfix_Attr_Plain_Enum)).variant.(^runtime.Type_Info_Enum)
	testing.expect(t, plain_enum_ti.attributes == nil, "plain enum attributes should be nil")

	struct_ti := runtime.type_info_base(type_info_of(Postfix_Attr_Struct)).variant.(^runtime.Type_Info_Struct)
	testing.expect_value(t, struct_ti.field_count, i32(5))
	testing.expect(t, struct_ti.attributes != nil, "struct attributes should be non-nil")
	if struct_ti.attributes != nil {
		sattrs := struct_ti.attributes[:struct_ti.field_count]
		testing.expect_value(t, len(sattrs[0]), 2)
		testing.expect_value(t, sattrs[0][0].name, "saved")
		testing.expect_value(t, sattrs[0][0].value, "")
		testing.expect_value(t, sattrs[0][1].name, "hashed")
		testing.expect_value(t, sattrs[0][1].value, "")

		testing.expect_value(t, struct_ti.tags[1], "fmt:\"v\"")
		testing.expect_value(t, len(sattrs[1]), 1)
		testing.expect_value(t, sattrs[1][0].name, "published")
		testing.expect_value(t, sattrs[1][0].value, "")

		testing.expect_value(t, len(sattrs[2]), 1)
		testing.expect_value(t, sattrs[2][0].name, "saved")
		testing.expect_value(t, sattrs[2][0].value, "")

		testing.expect_value(t, len(sattrs[3]), 1)
		testing.expect_value(t, sattrs[3][0].name, "hashed")
		testing.expect_value(t, sattrs[3][0].value, "")

		testing.expect_value(t, len(sattrs[4]), 0)
	}
}

@(test)
test_postfix_attributes_parser :: proc(t: ^testing.T) {
	context.allocator = context.temp_allocator
	runtime.DEFAULT_TEMP_ALLOCATOR_TEMP_GUARD()

	expect_attr_kv :: proc(t: ^testing.T, attr: ^ast.Attribute, expected_key, expected_val: string, loc := #caller_location) {
		testing.expect_value(t, len(attr.elems), 1, loc = loc)
		if len(attr.elems) != 1 { return }
		fv, ok := attr.elems[0].derived.(^ast.Field_Value)
		testing.expect(t, ok, "expected Field_Value in attribute", loc = loc)
		if !ok { return }
		key, key_ok := fv.field.derived.(^ast.Ident)
		val, val_ok := fv.value.derived.(^ast.Basic_Lit)
		testing.expect(t, key_ok, "expected Ident key", loc = loc)
		testing.expect(t, val_ok, "expected Basic_Lit value", loc = loc)
		if key_ok { testing.expect_value(t, key.name, expected_key, loc = loc) }
		if val_ok { testing.expect_value(t, val.tok.text, expected_val, loc = loc) }
	}

	expect_attr_ident :: proc(t: ^testing.T, elem: ^ast.Expr, expected_name: string, loc := #caller_location) {
		ident, ok := elem.derived.(^ast.Ident)
		testing.expect(t, ok, "expected Ident attribute element", loc = loc)
		if ok { testing.expect_value(t, ident.name, expected_name, loc = loc) }
	}

	file := ast.File{
		fullpath = "postfix_attrs.odin",
		src = `package main

Test_Enum :: enum {
	Config_Entry @(name = "configure"),
	Get_Param = 18 @(name = "param"),
	Set_Variable, @(name = "set")
	Entry,
	@(key = "pre")
	Prefixed,
	Tail @(name = "tail")
}

Plain_Enum :: enum {
	Alpha,
	Beta,
}

Test_Struct :: struct {
	body_type: int @(saved, hashed),
	tagged:    int ` + "`fmt:\"v\"`" + ` @(published),
	vel:       f32, @(saved)
	@(hashed)
	pre:       bool,
	plain:     u32,
}
`,
	}

	p := parser.default_parser()
	p.err = proc(pos: tokenizer.Pos, format: string, args: ..any) {
		message := fmt.tprintf(format, ..args)
		log.errorf("%s(%d:%d): %s", pos.file, pos.line, pos.column, message)
	}
	p.warn = proc(pos: tokenizer.Pos, format: string, args: ..any) {
		message := fmt.tprintf(format, ..args)
		log.warnf("%s(%d:%d): %s", pos.file, pos.line, pos.column, message)
	}

	ok := parser.parse_file(&p, &file)
	testing.expect(t, ok, "parser.parse_file failed")
	testing.expect_value(t, file.syntax_error_count, 0)
	testing.expect_value(t, len(file.decls), 3)
	if len(file.decls) != 3 { return }

	// 1. Test_Enum
	enum_decl := file.decls[0].derived.(^ast.Value_Decl)
	et := enum_decl.values[0].derived.(^ast.Enum_Type)
	testing.expect_value(t, len(et.fields), 6)
	testing.expect_value(t, len(et.attributes), 6)
	if len(et.attributes) == 6 {
		testing.expect_value(t, len(et.attributes[0]), 1)
		expect_attr_kv(t, et.attributes[0][0], "name", `"configure"`)

		testing.expect_value(t, len(et.attributes[1]), 1)
		expect_attr_kv(t, et.attributes[1][0], "name", `"param"`)

		testing.expect_value(t, len(et.attributes[2]), 1)
		expect_attr_kv(t, et.attributes[2][0], "name", `"set"`)

		testing.expect_value(t, len(et.attributes[3]), 0)

		testing.expect_value(t, len(et.attributes[4]), 1)
		expect_attr_kv(t, et.attributes[4][0], "key", `"pre"`)

		testing.expect_value(t, len(et.attributes[5]), 1)
		expect_attr_kv(t, et.attributes[5][0], "name", `"tail"`)
	}

	// Verify ast.clone and ast.walk handle Enum_Type.attributes
	cloned_et := ast.clone(enum_decl.values[0]).derived.(^ast.Enum_Type)
	testing.expect_value(t, len(cloned_et.attributes), 6)
	if len(cloned_et.attributes) == 6 && len(cloned_et.attributes[0]) == 1 {
		testing.expect(t, cloned_et.attributes[0][0] != et.attributes[0][0], "cloned enum attribute should be a distinct node")
		expect_attr_kv(t, cloned_et.attributes[0][0], "name", `"configure"`)
	}

	walked_attrs := 0
	visitor := ast.Visitor{
		visit = proc(v: ^ast.Visitor, node: ^ast.Node) -> ^ast.Visitor {
			if node != nil {
				if _, is_attr := node.derived.(^ast.Attribute); is_attr {
					(^int)(v.data)^ += 1
				}
			}
			return v
		},
		data = &walked_attrs,
	}
	ast.walk(&visitor, et)
	testing.expect_value(t, walked_attrs, 5)

	// 2. Plain_Enum
	plain_decl := file.decls[1].derived.(^ast.Value_Decl)
	plain_et := plain_decl.values[0].derived.(^ast.Enum_Type)
	testing.expect_value(t, len(plain_et.fields), 2)
	testing.expect(t, plain_et.attributes == nil, "plain enum AST attributes should be nil")

	// 3. Test_Struct
	struct_decl := file.decls[2].derived.(^ast.Value_Decl)
	st := struct_decl.values[0].derived.(^ast.Struct_Type)
	testing.expect_value(t, len(st.fields.list), 5)
	if len(st.fields.list) == 5 {
		f0 := st.fields.list[0]
		testing.expect_value(t, len(f0.attributes), 1)
		if len(f0.attributes) == 1 {
			testing.expect_value(t, len(f0.attributes[0].elems), 2)
			if len(f0.attributes[0].elems) == 2 {
				expect_attr_ident(t, f0.attributes[0].elems[0], "saved")
				expect_attr_ident(t, f0.attributes[0].elems[1], "hashed")
			}
		}

		f1 := st.fields.list[1]
		testing.expect_value(t, f1.tag.kind, tokenizer.Token_Kind.String)
		testing.expect_value(t, len(f1.attributes), 1)
		if len(f1.attributes) == 1 && len(f1.attributes[0].elems) == 1 {
			expect_attr_ident(t, f1.attributes[0].elems[0], "published")
		}

		f2 := st.fields.list[2]
		testing.expect_value(t, len(f2.attributes), 1)
		if len(f2.attributes) == 1 && len(f2.attributes[0].elems) == 1 {
			expect_attr_ident(t, f2.attributes[0].elems[0], "saved")
		}

		f3 := st.fields.list[3]
		testing.expect_value(t, len(f3.attributes), 1)
		if len(f3.attributes) == 1 && len(f3.attributes[0].elems) == 1 {
			expect_attr_ident(t, f3.attributes[0].elems[0], "hashed")
		}

		f4 := st.fields.list[4]
		testing.expect_value(t, len(f4.attributes), 0)
	}
}
