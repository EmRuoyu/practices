#ifndef JSON_MERGE_H
#define JSON_MERGE_H

#include "json_value.h"

// JSON Merge — combine two JSON objects
//   - 两个 object：递归合并，new_val 中的键覆盖 old_val
//   - 其他类型：new_val 直接替换 old_val

JsonValue json_merge(const JsonValue& old_val, const JsonValue& new_val);

#endif // JSON_MERGE_H
