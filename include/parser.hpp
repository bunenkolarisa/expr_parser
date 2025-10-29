#pragma once
#include "tree.hpp"
#include <string>
#include <stdexcept>
#include <cctype>

class Parser {
public:
    std::string text;
    size_t pos;

    Parser(const std::string& str);

    Tree parse();

private:
    char peek();
    char get();
    void skipSpaces();
    std::unique_ptr<Node> parseExpression(); // expr -> term ((+|-) term)*
    std::unique_ptr<Node> parseTerm();       // term -> factor ((*|/) factor)*
    std::unique_ptr<Node> parseFactor();     // factor -> number | '(' expr ')'
    std::unique_ptr<Node> parseNumber();
};
