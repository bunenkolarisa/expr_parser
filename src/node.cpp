#include "node.hpp"
#include <iomanip>
#include <cmath>

Value::Value(double v) : value(v) {}

void Value::print() const {
    if (std::floor(value) == value) // если целое, без .0
        std::cout << static_cast<int>(value);
    else
        std::cout << value;
}

double Value::eval() const {
    return value;
}

Op::Op(char op, std::unique_ptr<Node> l, std::unique_ptr<Node> r)
    : oper(op), left(std::move(l)), right(std::move(r)) {}

void Op::print() const {
    std::cout << "(";
    left->print();
    std::cout << " " << oper << " ";
    right->print();
    std::cout << ")";
}

double Op::eval() const {
    double a = left->eval();
    double b = right->eval();
    switch (oper) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/':
        if (b == 0) throw std::runtime_error("division by zero");
        return a / b;
    default:
        throw std::runtime_error("unknown operator");
    }
}
