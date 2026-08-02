#ifndef JSON_QUERY_H
#define JSON_QUERY_H

#include "json_value.h"
#include <string>
#include <vector>

// JSON path checks
//
// supported syntax:
//   "name"           → object["name"]
//   "address.city"   → object["address"]["city"]
//   "tags[0]"        → array[0]
//   "users[1].name"  → array[1]["name"]
//
// nullptr - path do not exist

const JsonValue* query(const JsonValue& root, const std::string& path);

std::string query_describe(const JsonValue& root, const std::string& path);

#endif // JSON_QUERY_H
