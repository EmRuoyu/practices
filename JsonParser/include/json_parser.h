#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "json_value.h"
#include "json_lexer.h"
#include <string>

// 递归下降 JSON 解析器
//
//   value  := object | array | string | number | true | false | null
//   object := '{' (string ':' value (',' string ':' value)*)? '}'
//   array  := '[' (value (',' value)*)? ']'

class JsonParser {
public:
    explicit JsonParser(std::string input);
    JsonValue parse();

private:
    JsonLexer lexer_;

    JsonValue parse_value();
    JsonValue parse_object();
    JsonValue parse_array();

    Token next_token();
    Token peek_token();

    void expect_token(Token expected);
    std::string expect_string_token();
};

JsonValue parse_json(const std::string& input);

#endif // JSON_PARSER_H
