#ifndef JSON_DIFF_H
#define JSON_DIFF_H

#include "json_value.h"
#include <string>
#include <vector>

// JSON Diff — compare two JSON value checks
//
// 用 std::variant 的类型检查来判断结构是否一致，
// 递归比较 object / array / 标量值

struct DiffEntry {
    std::string path;       
    std::string type;       // "added", "removed", "changed", "type_mismatch"
    std::string old_value;  
    std::string new_value;  
};


std::vector<DiffEntry> json_diff(const JsonValue& old_val, const JsonValue& new_val);

std::string format_diff(const std::vector<DiffEntry>& diffs);

#endif // JSON_DIFF_H
