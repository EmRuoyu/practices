#include "json_lexer.h"
#include <cctype>

JsonLexer::JsonLexer(std::string input) : input_(std::move(input)) {}

void JsonLexer::skip_whitespace() {
    while (pos_ < input_.size() && std::isspace(input_[pos_]))
        ++pos_;
}

Token JsonLexer::read_next() {
    skip_whitespace();

    if (pos_ >= input_.size())
        return TokEof{};

    char c = input_[pos_];

    // char token
    switch (c) {
        case '{': ++pos_; return TokLBrace{};
        case '}': ++pos_; return TokRBrace{};
        case '[': ++pos_; return TokLBracket{};
        case ']': ++pos_; return TokRBracket{};
        case ':': ++pos_; return TokColon{};
        case ',': ++pos_; return TokComma{};
    }

    // string
    if (c == '"') return read_string();

    // number
    if (std::isdigit(c) || c == '-')
        return read_number();

    // keywords：true / false / null
    if (input_.compare(pos_, 4, "true") == 0) {
        pos_ += 4;
        return TokBool{true};
    }
    if (input_.compare(pos_, 5, "false") == 0) {
        pos_ += 5;
        return TokBool{false};
    }
    if (input_.compare(pos_, 4, "null") == 0) {
        pos_ += 4;
        return TokNull{};
    }

    throw std::runtime_error(std::string("Unexpected character: '") + c + "' at position " + std::to_string(pos_));
}

Token JsonLexer::read_string() {
    ++pos_;  // skip '"'
    std::string result;

    while (pos_ < input_.size() && input_[pos_] != '"') {
        if (input_[pos_] == '\\') {
            ++pos_;  // skip /
            if (pos_ >= input_.size())
                throw std::runtime_error("Unterminated string escape");
            char esc = input_[pos_];
            switch (esc) {
                case '"':  result += '"';  break;
                case '\\': result += '\\'; break;
                case '/':  result += '/';  break;
                case 'n':  result += '\n'; break;
                case 't':  result += '\t'; break;
                case 'r':  result += '\r'; break;
                case 'b':  result += '\b'; break;
                case 'f':  result += '\f'; break;
                default:
                    throw std::runtime_error(std::string("Invalid escape character: \\") + esc);
            }
            ++pos_;
        } else {
            result += input_[pos_];
            ++pos_;
        }
    }

    if (pos_ >= input_.size())
        throw std::runtime_error("Unterminated string");

    ++pos_;  // skip '"'
    return TokString{std::move(result)};
}

Token JsonLexer::read_number() {
    size_t start = pos_;

    if (input_[pos_] == '-') ++pos_;
    while (pos_ < input_.size() && std::isdigit(input_[pos_]))
        ++pos_;

    if (pos_ < input_.size() && input_[pos_] == '.') {
        ++pos_;
        while (pos_ < input_.size() && std::isdigit(input_[pos_]))
            ++pos_;
    }

    if (pos_ < input_.size() && (input_[pos_] == 'e' || input_[pos_] == 'E')) {
        ++pos_;
        if (pos_ < input_.size() && (input_[pos_] == '+' || input_[pos_] == '-'))
            ++pos_;
        while (pos_ < input_.size() && std::isdigit(input_[pos_]))
            ++pos_;
    }

    double val = std::stod(input_.substr(start, pos_ - start));
    return TokNumber{val};
}

Token JsonLexer::next() {
    if (has_cached_) {
        has_cached_ = false;
        return cached_;
    }
    return read_next();
}

Token JsonLexer::peek() {
    if (!has_cached_) {
        cached_ = read_next();
        has_cached_ = true;
    }
    return cached_;
}
