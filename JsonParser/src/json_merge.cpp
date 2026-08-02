#include "json_merge.h"

JsonValue json_merge(const JsonValue& old_val, const JsonValue& new_val) {
    // combine if 2 objects
    if (old_val.is_object() && new_val.is_object()) {
        JsonObject result = old_val.as_object(); 
        const auto& new_obj = new_val.as_object();

        for (const auto& [key, new_child] : new_obj) {
            auto it = result.find(key);
            if (it != result.end()) {
                it->second = json_merge(it->second, new_child);
            } else {
                result[key] = new_child;
            }
        }

        return JsonValue(std::move(result));
    }

    return new_val;
}
