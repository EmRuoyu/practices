#include "json_parser.h"
#include <stdexcept>

JsonParser::JsonParser(std::string input) : lexer_(std::move(input)) {}

JsonValue JsonParser::parse() {
    JsonValue result = parse_value();
    if (!std::holds_alternative<TokEof>(lexer_.peek()))
        throw std::runtime_error("Unexpected token after JSON value");
    return result;
}

JsonValue JsonParser::parse_value() {
    Token tok = lexer_.peek();

    if (std::holds_alternative<TokLBrace>(tok))   return parse_object();
    if (std::holds_alternative<TokLBracket>(tok))  return parse_array();

    // string
    if (auto* s = std::get_if<TokString>(&tok)) {
        lexer_.next();
        return JsonValue(s->value);
    }

    // number
    if (auto* n = std::get_if<TokNumber>(&tok)) {
        lexer_.next();
        return JsonValue(n->value);
    }

    // bool
    if (auto* b = std::get_if<TokBool>(&tok)) {
        lexer_.next();
        return JsonValue(b->value);
    }

    // null
    if (std::holds_alternative<TokNull>(tok)) {
        lexer_.next();
        return JsonValue();
    }

    throw std::runtime_error("Expected JSON value");
}

JsonValue JsonParser::parse_object() {
    lexer_.next();  
    JsonObject obj;

    if (std::holds_alternative<TokRBrace>(lexer_.peek())) {
        lexer_.next();  
        return JsonValue(std::move(obj));
    }

    while (true) {
        std::string key = expect_string_token();

        if (!std::holds_alternative<TokColon>(lexer_.next()))
            throw std::runtime_error("Expected ':' after object key");

        obj[key] = parse_value();

        Token next = lexer_.next();
        if (std::holds_alternative<TokComma>(next))
            continue;
        if (std::holds_alternative<TokRBrace>(next))
            break;
        throw std::runtime_error("Expected ',' or '}' in object");
    }

    return JsonValue(std::move(obj));
}

JsonValue JsonParser::parse_array() {
    lexer_.next(); 
    JsonArray arr;

    if (std::holds_alternative<TokRBracket>(lexer_.peek())) {
        lexer_.next();  
        return JsonValue(std::move(arr));
    }

    while (true) {
        arr.push_back(parse_value());

        Token next = lexer_.next();
        if (std::holds_alternative<TokComma>(next))
            continue;
        if (std::holds_alternative<TokRBracket>(next))
            break;
        throw std::runtime_error("Expected ',' or ']' in array");
    }

    return JsonValue(std::move(arr));
}

Token JsonParser::next_token() {
    return lexer_.next();
}

Token JsonParser::peek_token() {
    return lexer_.peek();
}

std::string JsonParser::expect_string_token() {
    Token tok = lexer_.next();
    if (auto* s = std::get_if<TokString>(&tok))
        return s->value;
    throw std::runtime_error("Expected string token");
}

JsonValue parse_json(const std::string& input) {
    JsonParser parser(input);
    return parser.parse();
}
