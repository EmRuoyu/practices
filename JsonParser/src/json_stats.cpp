#include "json_stats.h"
#include <sstream>

// statics Visitor
static void stats_recursive(const JsonValue& value, int depth, JsonStats& stats) {
    stats.total_nodes++;
    stats.max_depth = std::max(stats.max_depth, depth);

    if (value.is_null()) {
        stats.null_count++;
        stats.leaf_count++;
    } else if (value.is_bool()) {
        stats.bool_count++;
        stats.leaf_count++;
    } else if (value.is_number()) {
        stats.number_count++;
        stats.leaf_count++;
    } else if (value.is_string()) {
        stats.string_count++;
        stats.leaf_count++;
    } else if (value.is_array()) {
        stats.array_count++;
        for (const auto& elem : value.as_array()) {
            stats_recursive(elem, depth + 1, stats);
        }
    } else if (value.is_object()) {
        stats.object_count++;
        for (const auto& [key, child] : value.as_object()) {
            stats_recursive(child, depth + 1, stats);
        }
    }
}

JsonStats compute_stats(const JsonValue& value) {
    JsonStats stats;
    stats_recursive(value, 0, stats);
    return stats;
}

std::string format_stats(const JsonStats& stats) {
    std::ostringstream oss;
    oss << "Total nodes:    " << stats.total_nodes << "\n";
    oss << "Max depth:      " << stats.max_depth << "\n";
    oss << "Leaf nodes:     " << stats.leaf_count << "\n";
    oss << "null:    " << stats.null_count << "\n";
    oss << "bool:    " << stats.bool_count << "\n";
    oss << "number:  " << stats.number_count << "\n";
    oss << "string:  " << stats.string_count << "\n";
    oss << "array:   " << stats.array_count << "\n";
    oss << "object:  " << stats.object_count << "\n";
    return oss.str();
}
