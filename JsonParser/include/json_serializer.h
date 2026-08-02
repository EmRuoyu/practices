#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include "json_value.h"
#include <string>

// JSON 序列化器 — 用 std::visit 将 JsonValue 转为 JSON 字符串

std::string to_json(const JsonValue& value);

std::string to_json_pretty(const JsonValue& value, int indent = 2);

#endif // JSON_SERIALIZER_H
