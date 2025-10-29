#include "tree.hpp"
#include <iostream>

Tree::Tree(std::unique_ptr<Node> r) : root(std::move(r)) {}

void Tree::print() const {
    if (root)
        root->print();
    std::cout << std::endl;
}
