#ifndef JSON_STATS_H
#define JSON_STATS_H

#include "json_value.h"
#include <string>
#include <map>

// JSON Stats — JSON tree structure
//
// traverse tree for:
//   - number of nodes
//   - depth
//   - nodes for each type

struct JsonStats {
    int total_nodes = 0;
    int max_depth = 0;
    int null_count = 0;
    int bool_count = 0;
    int number_count = 0;
    int string_count = 0;
    int array_count = 0;
    int object_count = 0;
    int leaf_count = 0;     
};

JsonStats compute_stats(const JsonValue& value);

std::string format_stats(const JsonStats& stats);

#endif // JSON_STATS_H
