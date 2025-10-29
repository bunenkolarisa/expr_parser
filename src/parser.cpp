#include "parser.hpp"
#include <cstdlib>
#include <iostream>

//constructor
Parser::Parser(const std::string& str) : text(str), pos(0) {}

//helpers 
char Parser::peek() {
    if (pos >= text.size()) return '\0';
    return text[pos];
}

char Parser::get() {
    if (pos >= text.size()) throw std::runtime_error("unexpected end of input");
    return text[pos++];
}

void Parser::skipSpaces() {
    while (std::isspace(peek())) pos++;
}

//Parse 
Tree Parser::parse() {
    auto result = parseExpression();
    skipSpaces();
    if (pos != text.size())
        throw std::runtime_error("unexpected characters at end");
    return Tree(std::move(result));
}

// expr -> term ((+|-) term)*
std::unique_ptr<Node> Parser::parseExpression() {
    auto node = parseTerm();
    while (true) {
        skipSpaces();
        char c = peek();
        if (c == '+' || c == '-') {
            get();
            auto right = parseTerm();
            node = std::make_unique<Op>(c, std::move(node), std::move(right));
        }
        else {
            break;
        }
    }
    return node;
}

// term -> factor ((*|/) factor)*
std::unique_ptr<Node> Parser::parseTerm() {
    auto node = parseFactor();
    while (true) {
        skipSpaces();
        char c = peek();
        if (c == '*' || c == '/') {
            get();
            auto right = parseFactor();
            node = std::make_unique<Op>(c, std::move(node), std::move(right));
        }
        else break;
    }
    return node;
}

// factor -> number | '(' expr ')'
std::unique_ptr<Node> Parser::parseFactor() {
    skipSpaces();
    if (peek() == '(') {
        get();
        auto node = parseExpression();
        skipSpaces();
        if (get() != ')')
            throw std::runtime_error("missing closing parenthesis");
        return node;
    }
    return parseNumber();
}

// number -> [0-9]+(. [0-9]+)?
std::unique_ptr<Node> Parser::parseNumber() {
    skipSpaces();
    size_t start = pos;
    bool dotFound = false;
    while (isdigit(peek()) || (!dotFound && peek() == '.')) {
        if (peek() == '.') dotFound = true;
        get();
    }
    if (start == pos) throw std::runtime_error("expected number");
    double value = std::stod(text.substr(start, pos - start));
    return std::make_unique<Value>(value);
}
