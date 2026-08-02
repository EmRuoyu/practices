#include "json_serializer.h"
#include <sstream>
#include <cmath>

// Visitor

struct CompactVisitor {
    std::string operator()(std::monostate) const {
        return "null";
    }
    std::string operator()(bool b) const {
        return b ? "true" : "false";
    }
    std::string operator()(double d) const {
        if (std::isinf(d)) return d > 0 ? "1e999" : "-1e999";
        if (std::isnan(d)) return "null";
        std::ostringstream oss;
        oss << d;
        return oss.str();
    }
    std::string operator()(const std::string& s) const {
        std::string out = "\"";
        for (char c : s) {
            switch (c) {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\n': out += "\\n";  break;
                case '\t': out += "\\t";  break;
                case '\r': out += "\\r";  break;
                case '\b': out += "\\b";  break;
                case '\f': out += "\\f";  break;
                default:   out += c;
            }
        }
        out += "\"";
        return out;
    }
    std::string operator()(const JsonArray& arr) const {
        std::string out = "[";
        for (size_t i = 0; i < arr.size(); ++i) {
            out += std::visit(CompactVisitor{}, arr[i].variant());
            if (i + 1 < arr.size()) out += ",";
        }
        out += "]";
        return out;
    }
    std::string operator()(const JsonObject& obj) const {
        std::string out = "{";
        size_t i = 0;
        for (const auto& [key, value] : obj) {
            out += CompactVisitor{}(key);
            out += ":";
            out += std::visit(CompactVisitor{}, value.variant());
            if (++i < obj.size()) out += ",";
        }
        out += "}";
        return out;
    }
};

// 格式化序列化 Visitor（带缩进）

struct PrettyVisitor {
    int indent;
    int level;

    PrettyVisitor(int indent, int level = 0)
        : indent(indent), level(level) {}

    std::string pad() const {
        return std::string(indent * level, ' ');
    }

    std::string pad_next() const {
        return std::string(indent * (level + 1), ' ');
    }

    std::string operator()(std::monostate) const {
        return "null";
    }
    std::string operator()(bool b) const {
        return b ? "true" : "false";
    }
    std::string operator()(double d) const {
        if (std::isinf(d)) return d > 0 ? "1e999" : "-1e999";
        if (std::isnan(d)) return "null";
        std::ostringstream oss;
        oss << d;
        return oss.str();
    }
    std::string operator()(const std::string& s) const {
        return CompactVisitor{}(s);
    }
    std::string operator()(const JsonArray& arr) const {
        if (arr.empty()) return "[]";
        std::string out = "[\n";
        for (size_t i = 0; i < arr.size(); ++i) {
            out += pad_next();
            out += std::visit(PrettyVisitor(indent, level + 1), arr[i].variant());
            if (i + 1 < arr.size()) out += ",";
            out += "\n";
        }
        out += pad() + "]";
        return out;
    }
    std::string operator()(const JsonObject& obj) const {
        if (obj.empty()) return "{}";
        std::string out = "{\n";
        size_t i = 0;
        for (const auto& [key, value] : obj) {
            out += pad_next();
            out += CompactVisitor{}(key);
            out += ": ";
            out += std::visit(PrettyVisitor(indent, level + 1), value.variant());
            if (++i < obj.size()) out += ",";
            out += "\n";
        }
        out += pad() + "}";
        return out;
    }
};


std::string to_json(const JsonValue& value) {
    return std::visit(CompactVisitor{}, value.variant());
}

std::string to_json_pretty(const JsonValue& value, int indent) {
    return std::visit(PrettyVisitor(indent), value.variant());
}
