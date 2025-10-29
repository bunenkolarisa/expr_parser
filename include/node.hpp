#pragma once
#include <iostream>
#include <stdexcept>
#include <memory>

// Базовый узел дерева
class Node {
public:
    virtual ~Node() = default;
    virtual void print() const = 0;
    virtual double eval() const = 0;
};

// Числовое значение
class Value : public Node {
public:
    double value;

    Value(double v);
    void print() const override;
    double eval() const override;
};

// Бинарная операция (+, -, *, /)
class Op : public Node {
public:
    char oper;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    Op(char op, std::unique_ptr<Node> l, std::unique_ptr<Node> r);
    void print() const override;
    double eval() const override;
};
