#include "json_tests.h"
#include "json_parser.h"
#include "json_serializer.h"
#include "json_query.h"
#include "json_diff.h"
#include "json_merge.h"
#include "json_stats.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static std::string read_file(const std::string& path) {
    std::ifstream f(path);
    if (!f) throw std::runtime_error("Cannot open file: " + path);
    std::ostringstream oss;
    oss << f.rdbuf();
    return oss.str();
}

static void print_section(const std::string& title) {
    std::cout << "\n" << title << "\n";
}

void run_all_tests() {
    std::string test_json = R"({
        "name": "Alice",
        "age": 30,
        "isStudent": false,
        "gpa": 3.85,
        "courses": ["CS101", "MATH201", "PHYS301"],
        "address": {
            "city": "Shanghai",
            "zip": "200000",
            "coords": [31.23, 121.47]
        },
        "scores": [
            {"subject": "Math", "score": 95},
            {"subject": "English", "score": 88},
            {"subject": "Physics", "score": 92}
        ],
        "metadata": null
    })";

    print_section("1. Parse JSON string");
    JsonValue root = parse_json(test_json);
    std::cout << "Parsed successfully.\n";
    std::cout << "Root type: " << (root.is_object() ? "object" : "other") << "\n";
    std::cout << "Root keys: " << root.as_object().size() << "\n";

    print_section("2. Compact Serialization (std::visit)");
    std::cout << to_json(root) << "\n";

    print_section("3. Pretty Serialization (std::visit + recursive)");
    std::cout << to_json_pretty(root, 2) << "\n";

    print_section("4. Type Checking (std::holds_alternative)");
    std::cout << "name is string:  " << root["name"].is_string() << "\n";
    std::cout << "age is number:   " << root["age"].is_number() << "\n";
    std::cout << "isStudent is bool: " << root["isStudent"].is_bool() << "\n";
    std::cout << "metadata is null: " << root["metadata"].is_null() << "\n";
    std::cout << "courses is array: " << root["courses"].is_array() << "\n";

    print_section("5. Value Access (std::get)");
    std::cout << "name: " << root["name"].as_string() << "\n";
    std::cout << "age: " << root["age"].as_number() << "\n";
    std::cout << "isStudent: " << std::boolalpha << root["isStudent"].as_bool() << "\n";
    std::cout << "courses[0]: " << root["courses"][0].as_string() << "\n";
    std::cout << "courses[2]: " << root["courses"][2].as_string() << "\n";

    print_section("6. Path Query (a.b.c / a[0] syntax)");
    std::cout << query_describe(root, "name") << "\n";
    std::cout << query_describe(root, "address.city") << "\n";
    std::cout << query_describe(root, "address.coords[0]") << "\n";
    std::cout << query_describe(root, "courses[1]") << "\n";
    std::cout << query_describe(root, "scores[0].subject") << "\n";
    std::cout << query_describe(root, "scores[2].score") << "\n";
    std::cout << query_describe(root, "nonexistent.path") << "\n";

    print_section("7. Safe Access (std::get_if)");
    if (auto* p = std::get_if<JsonObject>(&const_cast<JsonVariant&>(root["address"].variant()))) {
        std::cout << "address.city: " << p->at("city").as_string() << "\n";
        std::cout << "address.zip: " << p->at("zip").as_string() << "\n";
    }

    print_section("8. Round-trip: parse, serialize, parse, serialize");
    std::string serialized = to_json(root);
    JsonValue reparsed = parse_json(serialized);
    std::string reserialized = to_json(reparsed);
    std::cout << "Round-trip identical: " << (serialized == reserialized ? "YES" : "NO") << "\n";

    print_section("9. Build JSON programmatically");
    JsonObject obj;
    obj["project"] = JsonValue("JsonParser");
    obj["version"] = JsonValue(1.0);
    obj["features"] = JsonArray{
        JsonValue("parse"),
        JsonValue("serialize"),
        JsonValue("query")
    };
    obj["active"] = JsonValue(true);
    obj["notes"] = JsonValue();

    JsonValue built(std::move(obj));
    std::cout << to_json_pretty(built, 2) << "\n";

    print_section("10. Parse from file: example.json");
    try {
        std::string content = read_file("example.json");
        JsonValue file_root = parse_json(content);
        std::cout << to_json_pretty(file_root, 2) << "\n";
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    print_section("11. JSON Stats (recursive traversal)");
    JsonStats stats = compute_stats(root);
    std::cout << format_stats(stats);

    print_section("12. JSON Diff (compare two JSON values)");
    std::string modified_json = R"({
        "name": "Alice",
        "age": 31,
        "isStudent": false,
        "gpa": 3.9,
        "courses": ["CS101", "MATH201", "CHEM401"],
        "address": {
            "city": "Beijing",
            "zip": "200000",
            "coords": [31.23, 121.47]
        },
        "scores": [
            {"subject": "Math", "score": 95},
            {"subject": "English", "score": 90},
            {"subject": "Physics", "score": 92},
            {"subject": "Chemistry", "score": 85}
        ],
        "metadata": "updated",
        "graduated": true
    })";
    JsonValue modified = parse_json(modified_json);
    auto diffs = json_diff(root, modified);
    std::cout << format_diff(diffs);

    print_section("13. JSON Merge (deep merge two objects)");
    std::string patch_json = R"({
        "age": 32,
        "address": {
            "city": "Shenzhen"
        },
        "email": "alice@example.com"
    })";
    JsonValue patch = parse_json(patch_json);
    JsonValue merged = json_merge(root, patch);
    std::cout << "Merged result:\n";
    std::cout << to_json_pretty(merged, 2) << "\n";

    print_section("14. Stats on Merged Result");
    JsonStats merged_stats = compute_stats(merged);
    std::cout << format_stats(merged_stats);

    print_section("15. Error Handling");
    try {
        JsonValue bad = parse_json("{invalid}");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    try {
        JsonValue bad = parse_json("{\"missing\": ");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("16. Empty Structures");
    JsonValue empty_obj = parse_json("{}");
    std::cout << "Empty object: " << to_json(empty_obj) << "\n";
    JsonValue empty_arr = parse_json("[]");
    std::cout << "Empty array: " << to_json(empty_arr) << "\n";
    std::cout << "Empty object is_object: " << empty_obj.is_object() << "\n";
    std::cout << "Empty array is_array: " << empty_arr.is_array() << "\n";

    print_section("17. Scalar Values");
    JsonValue j_null = parse_json("null");
    JsonValue j_true = parse_json("true");
    JsonValue j_false = parse_json("false");
    JsonValue j_int = parse_json("42");
    JsonValue j_float = parse_json("3.14159");
    JsonValue j_str = parse_json("\"hello world\"");
    std::cout << "null: " << to_json(j_null) << " (is_null: " << j_null.is_null() << ")\n";
    std::cout << "true: " << to_json(j_true) << " (is_bool: " << j_true.is_bool() << ")\n";
    std::cout << "false: " << to_json(j_false) << " (is_bool: " << j_false.is_bool() << ")\n";
    std::cout << "42: " << to_json(j_int) << " (is_number: " << j_int.is_number() << ")\n";
    std::cout << "3.14159: " << to_json(j_float) << " (is_number: " << j_float.is_number() << ")\n";
    std::cout << "\"hello world\": " << to_json(j_str) << " (is_string: " << j_str.is_string() << ")\n";

    print_section("18. Negative Numbers");
    JsonValue neg_int = parse_json("-100");
    JsonValue neg_float = parse_json("-0.001");
    JsonValue neg_exp = parse_json("-1.5e-3");
    std::cout << "-100: " << neg_int.as_number() << "\n";
    std::cout << "-0.001: " << neg_float.as_number() << "\n";
    std::cout << "-1.5e-3: " << neg_exp.as_number() << "\n";

    print_section("19. Scientific Notation");
    JsonValue exp1 = parse_json("1e10");
    JsonValue exp2 = parse_json("1.23E+5");
    JsonValue exp3 = parse_json("6.022e23");
    std::cout << "1e10: " << exp1.as_number() << "\n";
    std::cout << "1.23E+5: " << exp2.as_number() << "\n";
    std::cout << "6.022e23: " << exp3.as_number() << "\n";

    print_section("20. String Escape Sequences");
    std::string escaped_json = R"({"msg":"line1\nline2\ttabbed\\back\"quote"})";
    JsonValue escaped = parse_json(escaped_json);
    std::cout << "Parsed: " << to_json(escaped) << "\n";
    std::cout << "Raw string: " << escaped["msg"].as_string() << "\n";

    print_section("21. Nested Arrays (3 levels)");
    std::string nested_arr = R"([[1, 2], [3, 4], [5, [6, 7]]])";
    JsonValue nested = parse_json(nested_arr);
    std::cout << to_json_pretty(nested, 2) << "\n";
    std::cout << "[0][1]: " << nested[0][1].as_number() << "\n";
    std::cout << "[2][1][0]: " << nested[2][1][0].as_number() << "\n";

    print_section("22. Deeply Nested Object (4 levels)");
    std::string deep_json = R"({"a":{"b":{"c":{"d":{"value":99}}}}})";
    JsonValue deep = parse_json(deep_json);
    std::cout << query_describe(deep, "a.b.c.d.value") << "\n";
    JsonStats deep_stats = compute_stats(deep);
    std::cout << "Max depth: " << deep_stats.max_depth << "\n";

    print_section("23. Array of Mixed Types");
    std::string mixed_json = R"([1, "two", true, null, 3.14, [1,2], {"key":"val"}])";
    JsonValue mixed = parse_json(mixed_json);
    std::cout << to_json_pretty(mixed, 2) << "\n";
    for (size_t i = 0; i < mixed.as_array().size(); ++i) {
        const auto& elem = mixed[i];
        std::cout << "[" << i << "] type: ";
        if (elem.is_number()) std::cout << "number (" << elem.as_number() << ")";
        else if (elem.is_string()) std::cout << "string (\"" << elem.as_string() << "\")";
        else if (elem.is_bool()) std::cout << "bool (" << elem.as_bool() << ")";
        else if (elem.is_null()) std::cout << "null";
        else if (elem.is_array()) std::cout << "array (size " << elem.as_array().size() << ")";
        else if (elem.is_object()) std::cout << "object (size " << elem.as_object().size() << ")";
        std::cout << "\n";
    }

    print_section("24. Unicode Characters in Strings");
    std::string unicode_json = R"({"chinese":"你好","emoji":"test","symbol":"©"})";
    JsonValue unicode = parse_json(unicode_json);
    std::cout << to_json(unicode) << "\n";
    std::cout << "chinese: " << unicode["chinese"].as_string() << "\n";
    std::cout << "symbol: " << unicode["symbol"].as_string() << "\n";

    print_section("25. Large Array Performance");
    JsonArray large_arr;
    for (int i = 0; i < 1000; ++i)
        large_arr.push_back(JsonValue(static_cast<double>(i)));
    JsonValue large(std::move(large_arr));
    JsonStats large_stats = compute_stats(large);
    std::cout << "Array size: " << large.as_array().size() << "\n";
    std::cout << "Total nodes: " << large_stats.total_nodes << "\n";
    std::cout << "[0]: " << large[0].as_number() << "\n";
    std::cout << "[500]: " << large[500].as_number() << "\n";
    std::cout << "[999]: " << large[999].as_number() << "\n";
    std::string large_serialized = to_json(large);
    JsonValue large_reparsed = parse_json(large_serialized);
    std::cout << "Round-trip identical: " << (large_serialized == to_json(large_reparsed) ? "YES" : "NO") << "\n";

    print_section("26. Diff: Identical Objects (no diff)");
    auto no_diffs = json_diff(root, root);
    std::cout << format_diff(no_diffs);

    print_section("27. Diff: Completely Different Objects");
    JsonValue obj_a = parse_json(R"({"x": 1, "y": 2})");
    JsonValue obj_b = parse_json(R"({"p": 3, "q": 4})");
    auto all_diffs = json_diff(obj_a, obj_b);
    std::cout << format_diff(all_diffs);

    print_section("28. Diff: Array Length Change");
    JsonValue arr_short = parse_json("[1, 2, 3]");
    JsonValue arr_long = parse_json("[1, 2, 3, 4, 5]");
    auto arr_diffs = json_diff(arr_short, arr_long);
    std::cout << format_diff(arr_diffs);

    print_section("29. Merge: Overwrite Scalar with Object");
    JsonValue base = parse_json(R"({"data": "old"})");
    JsonValue patch2 = parse_json(R"({"data": {"nested": true}})");
    JsonValue merged2 = json_merge(base, patch2);
    std::cout << to_json_pretty(merged2, 2) << "\n";

    print_section("30. Merge: Multiple Nested Levels");
    JsonValue base2 = parse_json(R"({"a": {"b": {"c": 1, "d": 2}}})");
    JsonValue patch3 = parse_json(R"({"a": {"b": {"c": 99, "e": 3}, "f": 4}})");
    JsonValue merged3 = json_merge(base2, patch3);
    std::cout << to_json_pretty(merged3, 2) << "\n";

    print_section("31. Query: Deep Array Access");
    std::string complex_json = R"({
        "matrix": [[1,2,3],[4,5,6],[7,8,9]],
        "users": [
            {"name":"Tom","scores":[80,90]},
            {"name":"Jerry","scores":[70,85]}
        ]
    })";
    JsonValue complex = parse_json(complex_json);
    std::cout << query_describe(complex, "matrix[1][2]") << "\n";
    std::cout << query_describe(complex, "matrix[0][0]") << "\n";
    std::cout << query_describe(complex, "users[0].name") << "\n";
    std::cout << query_describe(complex, "users[1].scores[1]") << "\n";
    std::cout << query_describe(complex, "users[0].scores[0]") << "\n";

    print_section("32. Error: Trailing Comma in Object");
    try {
        JsonValue bad = parse_json(R"({"a": 1,})");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("33. Error: Trailing Comma in Array");
    try {
        JsonValue bad = parse_json("[1, 2, 3,]");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("34. Error: Missing Closing Brace");
    try {
        JsonValue bad = parse_json(R"({"a": {"b": 1})");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("35. Error: Invalid Number Format");
    try {
        JsonValue bad = parse_json("1.2.3");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("36. Error: Unterminated String");
    try {
        JsonValue bad = parse_json("\"hello world");
    } catch (const std::exception& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("37. Error: Access Wrong Type");
    try {
        root["name"].as_number();
    } catch (const std::bad_variant_access& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("38. Error: Array Out of Bounds");
    try {
        root["courses"][100].as_string();
    } catch (const std::out_of_range& e) {
        std::cout << "Caught: " << e.what() << "\n";
    }

    print_section("39. Stats: All Scalar Types");
    JsonValue all_types = parse_json(R"({
        "a_null": null,
        "a_bool": true,
        "a_int": 42,
        "a_float": 3.14,
        "a_str": "test",
        "a_arr": [1, 2, 3],
        "a_obj": {"x": 1}
    })");
    JsonStats at_stats = compute_stats(all_types);
    std::cout << format_stats(at_stats);

    std::cout << "\nAll tests completed.\n";
}
