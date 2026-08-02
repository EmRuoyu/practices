#ifndef JSON_VALUE_H
#define JSON_VALUE_H

#include <variant>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <stdexcept>

// JsonValue —  std::variant represent JSON types
//
// JSON 6 value types：
//   null, bool, number, string, array, object
//  variant ensure type without running type-tag

class JsonValue;

using JsonArray  = std::vector<JsonValue>;
using JsonObject = std::map<std::string, JsonValue>;

using JsonVariant = std::variant<
    std::monostate,    // null
    bool,              // true / false
    double,            // number
    std::string,       // string
    JsonArray,         // array
    JsonObject         // object
>;

class JsonValue {
public:
    //construct
    JsonValue() : data_(std::monostate{}) {}                    // null
    JsonValue(std::nullptr_t) : data_(std::monostate{}) {}      // null
    JsonValue(bool b) : data_(b) {}
    JsonValue(int n) : data_(static_cast<double>(n)) {}
    JsonValue(double d) : data_(d) {}
    JsonValue(const char* s) : data_(std::string(s)) {}
    JsonValue(std::string s) : data_(std::move(s)) {}
    JsonValue(JsonArray arr) : data_(std::move(arr)) {}
    JsonValue(JsonObject obj) : data_(std::move(obj)) {}

    //type checks
    bool is_null()   const { return std::holds_alternative<std::monostate>(data_); }
    bool is_bool()   const { return std::holds_alternative<bool>(data_); }
    bool is_number() const { return std::holds_alternative<double>(data_); }
    bool is_string() const { return std::holds_alternative<std::string>(data_); }
    bool is_array()  const { return std::holds_alternative<JsonArray>(data_); }
    bool is_object() const { return std::holds_alternative<JsonObject>(data_); }

    // access value(errors)
    bool as_bool()   const { return std::get<bool>(data_); }
    double as_number() const { return std::get<double>(data_); }
    const std::string& as_string() const { return std::get<std::string>(data_); }
    const JsonArray&  as_array()  const { return std::get<JsonArray>(data_); }
    const JsonObject& as_object() const { return std::get<JsonObject>(data_); }

    JsonArray&  as_array()  { return std::get<JsonArray>(data_); }
    JsonObject& as_object() { return std::get<JsonObject>(data_); }


    // object
    JsonValue& operator[](const std::string& key) {
        if (!is_object())
            throw std::runtime_error("Value is not an object");
        return as_object()[key];
    }

    // array
    const JsonValue& operator[](size_t index) const {
        if (!is_array())
            throw std::runtime_error("Value is not an array");
        if (index >= as_array().size())
            throw std::out_of_range("Array index out of range");
        return as_array()[index];
    }

    // array (non-cost)
    JsonValue& operator[](size_t index) {
        if (!is_array())
            throw std::runtime_error("Value is not an array");
        if (index >= as_array().size())
            throw std::out_of_range("Array index out of range");
        return as_array()[index];
    }

    // 获取 variant 的底层引用（供 Serializer 等外部 Visitor 使用）
    const JsonVariant& variant() const { return data_; }

private:
    JsonVariant data_;
};

#endif // JSON_VALUE_H
