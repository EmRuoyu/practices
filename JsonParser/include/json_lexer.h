#ifndef JSON_LEXER_H
#define JSON_LEXER_H

#include <variant>
#include <string>
#include <stdexcept>

// Token type represented wtih std::variant

struct TokLBrace   { };   // {
struct TokRBrace   { };   // }
struct TokLBracket { };   // [
struct TokRBracket { };   // ]
struct TokColon    { };   // :
struct TokComma    { };   // ,
struct TokString  { std::string value; };
struct TokNumber  { double value; };
struct TokBool    { bool value; };
struct TokNull    { };
struct TokEof     { };

using Token = std::variant<
    TokLBrace, TokRBrace,
    TokLBracket, TokRBracket,
    TokColon, TokComma,
    TokString, TokNumber,
    TokBool, TokNull,
    TokEof
>;


class JsonLexer {
public:
    explicit JsonLexer(std::string input);

    // 返回下一个 token（消费）
    Token next();

    // 查看下一个 token（不消费）
    Token peek();

private:
    std::string input_;
    size_t pos_ = 0;
    Token cached_;
    bool has_cached_ = false;

    Token read_next();
    void skip_whitespace();
    Token read_string();
    Token read_number();
    // keywords（true / false / null）
    Token read_keyword(const std::string& keyword, Token tok);
};

#endif // JSON_LEXER_H
