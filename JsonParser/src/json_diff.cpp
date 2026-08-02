#include "json_diff.h"
#include "json_serializer.h"
#include <sstream>

// 将 JsonValue 简要描述为字符串（用于 diff 输出）
static std::string brief(const JsonValue& v) {
    if (v.is_null())   return "null";
    if (v.is_bool())   return v.as_bool() ? "true" : "false";
    if (v.is_number()) {
        std::ostringstream oss;
        oss << v.as_number();
        return oss.str();
    }
    if (v.is_string()) return "\"" + v.as_string() + "\"";
    if (v.is_array())  return "[array, " + std::to_string(v.as_array().size()) + " items]";
    if (v.is_object()) return "{object, " + std::to_string(v.as_object().size()) + " keys}";
    return "?";
}


static void diff_recursive(const JsonValue& old_val,
                           const JsonValue& new_val,
                           const std::string& path,
                           std::vector<DiffEntry>& diffs) {
    // different type → type_mismatch
    if (old_val.variant().index() != new_val.variant().index()) {
        diffs.push_back({path, "type_mismatch", brief(old_val), brief(new_val)});
        return;
    }

    // 2 object compared by key
    if (old_val.is_object() && new_val.is_object()) {
        const auto& old_obj = old_val.as_object();
        const auto& new_obj = new_val.as_object();

        // old key
        for (const auto& [key, old_child] : old_obj) {
            std::string child_path = path.empty() ? key : path + "." + key;
            auto it = new_obj.find(key);
            if (it == new_obj.end()) {
                diffs.push_back({child_path, "removed", brief(old_child), ""});
            } else {
                diff_recursive(old_child, it->second, child_path, diffs);
            }
        }

        // new key
        for (const auto& [key, new_child] : new_obj) {
            if (old_obj.find(key) == old_obj.end()) {
                std::string child_path = path.empty() ? key : path + "." + key;
                diffs.push_back({child_path, "added", "", brief(new_child)});
            }
        }
        return;
    }

    //  array compared by elements
    if (old_val.is_array() && new_val.is_array()) {
        const auto& old_arr = old_val.as_array();
        const auto& new_arr = new_val.as_array();
        size_t common = std::min(old_arr.size(), new_arr.size());

        for (size_t i = 0; i < common; ++i) {
            std::string child_path = path + "[" + std::to_string(i) + "]";
            diff_recursive(old_arr[i], new_arr[i], child_path, diffs);
        }

        // new
        for (size_t i = common; i < new_arr.size(); ++i) {
            std::string child_path = path + "[" + std::to_string(i) + "]";
            diffs.push_back({child_path, "added", "", brief(new_arr[i])});
        }

        // old
        for (size_t i = common; i < old_arr.size(); ++i) {
            std::string child_path = path + "[" + std::to_string(i) + "]";
            diffs.push_back({child_path, "removed", brief(old_arr[i]), ""});
        }
        return;
    }

    // 标量值比较
    if (old_val.is_bool() && old_val.as_bool() != new_val.as_bool()) {
        diffs.push_back({path, "changed", brief(old_val), brief(new_val)});
    } else if (old_val.is_number() && old_val.as_number() != new_val.as_number()) {
        diffs.push_back({path, "changed", brief(old_val), brief(new_val)});
    } else if (old_val.is_string() && old_val.as_string() != new_val.as_string()) {
        diffs.push_back({path, "changed", brief(old_val), brief(new_val)});
    }
}

std::vector<DiffEntry> json_diff(const JsonValue& old_val, const JsonValue& new_val) {
    std::vector<DiffEntry> diffs;
    diff_recursive(old_val, new_val, "", diffs);
    return diffs;
}

std::string format_diff(const std::vector<DiffEntry>& diffs) {
    if (diffs.empty()) {
        return "No differences found.\n";
    }

    std::ostringstream oss;
    oss << "Found " << diffs.size() << " difference(s):\n";
    for (const auto& d : diffs) {
        oss << "  [" << d.type << "] " << d.path;
        if (d.type == "changed") {
            oss << ": " << d.old_value << " -> " << d.new_value;
        } else if (d.type == "added") {
            oss << ": " << d.new_value;
        } else if (d.type == "removed") {
            oss << ": " << d.old_value;
        } else if (d.type == "type_mismatch") {
            oss << ": " << d.old_value << " -> " << d.new_value;
        }
        oss << "\n";
    }
    return oss.str();
}
