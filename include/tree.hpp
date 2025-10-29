#pragma once
#include "node.hpp"
#include <memory>

class Tree {
public:
    std::unique_ptr<Node> root;

    Tree(std::unique_ptr<Node> r);
    void print() const;
};
