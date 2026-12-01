package odin_run

lane_count :: proc "contextless" () -> int {
	return 1
}

lane_index :: proc "contextless" () -> int {
	return 0
}

// Returns this lane's half-open range within [0, count).
lane_range :: proc "contextless" (count: int) -> (first, past_last: int) {
	width := lane_count()
	index := lane_index()
	per_lane, remainder := count / width, count % width
	first = index * per_lane + min(index, remainder)
	past_last = first + per_lane + int(index < remainder)
	return
}

// Every lane in the group must reach the same barriers in the same order.
lane_sync :: proc "contextless" () {}

// Publishes lane zero's word to every lane in the group.
lane_broadcast :: proc "contextless" (word: uintptr) -> uintptr {
	return word
}

// Runs entry with the same data on each lane and joins the group before returning.
// Outside #run this runs entry on the calling thread.
// Use caller-owned storage for results that must survive a lane's return.
run_lanes :: proc(entry: proc(rawptr), data: rawptr) {
	entry(data)
}

// For phases whose results can be discarded. Returns false when wider execution
// reaches unprepared compiler data. After the group joins, the caller can discard
// its partial results and run entry once outside the group.
@(require_results)
try_run_lanes :: proc(entry: proc(rawptr), data: rawptr) -> bool {
	entry(data)
	return true
}

Attribute_Value_Kind :: enum u8 {None, Identifier, String, Expression}

Procedure_Attribute :: struct {
	name, value: string,
	value_kind: Attribute_Value_Kind,
}

Parameter_Type_Kind :: enum u8 {Other, Identifier, Selector, Pointer_Identifier, Pointer_Selector}

Procedure_Parameter :: struct {
	name, type_expression, type_name: string,
	type_kind: Parameter_Type_Kind,
	has_default, has_flags: bool,
}

When_Branch :: enum u8 {None, Then, Else}

Procedure_Declaration :: struct {
	name, file: string,
	line, column: i32,
	attributes: []Procedure_Attribute,
	parameters: []Procedure_Parameter,
	results: []string,
	when_condition, when_condition_name: string,
	when_depth: i32,
	when_branch: When_Branch,
	when_has_else, single_value, is_mutable, has_body, is_generic: bool,
}

Package_Declarations :: struct {
	name: string,
	procedures: []Procedure_Declaration,
}

// The #run owner can read the parsed package before starting lanes. The records are in file and source order.
// With an attribute filter, matching declarations include malformed ones for validation. Native code has no AST.
@(require_results)
package_declarations :: proc "contextless" (directory: string, attribute_names: []string = nil) -> Package_Declarations {
	return {}
}
