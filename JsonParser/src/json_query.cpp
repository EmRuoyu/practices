#include "json_query.h"
#include <sstream>
#include <cctype>

// path segments
// "users[1].name" → ["users", "[1]", "name"]
static std::vector<std::string> parse_path(const std::string& path) {
    std::vector<std::string> segments;
    std::string current;

    for (size_t i = 0; i < path.size(); ++i) {
        char c = path[i];

        if (c == '.') {
            if (!current.empty()) {
                segments.push_back(current);
                current.clear();
            }
        } else if (c == '[') {
            if (!current.empty()) {
                segments.push_back(current);
                current.clear();
            }

            std::string index;
            ++i;
            while (i < path.size() && path[i] != ']') {
                index += path[i];
                ++i;
            }
            segments.push_back("[" + index + "]");
        } else {
            current += c;
        }
    }

    if (!current.empty())
        segments.push_back(current);

    return segments;
}

const JsonValue* query(const JsonValue& root, const std::string& path) {
    auto segments = parse_path(path);
    const JsonValue* current = &root;

    for (const auto& seg : segments) {
        if (seg[0] == '[') {
            if (!current->is_array()) return nullptr;
            int index = std::stoi(seg.substr(1, seg.size() - 2));
            const auto& arr = current->as_array();
            if (index < 0 || static_cast<size_t>(index) >= arr.size())
                return nullptr;
            current = &arr[index];
        } else {
            if (!current->is_object()) return nullptr;
            const auto& obj = current->as_object();
            auto it = obj.find(seg);
            if (it == obj.end()) return nullptr;
            current = &it->second;
        }
    }

    return current;
}

static std::string value_to_string(const JsonValue& v) {
    if (v.is_null())   return "null";
    if (v.is_bool())   return v.as_bool() ? "true" : "false";
    if (v.is_number()) {
        std::ostringstream oss;
        oss << v.as_number();
        return oss.str();
    }
    if (v.is_string()) return "\"" + v.as_string() + "\"";
    if (v.is_array())  return "[array, size=" + std::to_string(v.as_array().size()) + "]";
    if (v.is_object()) return "[object, size=" + std::to_string(v.as_object().size()) + "]";
    return "?";
}

std::string query_describe(const JsonValue& root, const std::string& path) {
    const JsonValue* result = query(root, path);
    if (!result)
        return path + ": (not found)";
    return path + ": " + value_to_string(*result);
}
