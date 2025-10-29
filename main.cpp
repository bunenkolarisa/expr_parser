#include "parser.hpp"
#include <iostream>

int main() {
    std::string tests[] = {
        "3-2-1",
        "3-(2-1)",
        "10+20",
        "10+20*3",
        "(10+20)*3",
        "100/10/2",
        "8/2*2",
        "42",
        "(5+3)*(2-1)",
        "7*(8+(9-4)*2)",
        "7.5+2.25",
        "10/(4-4)" // тест на деление на 0
    };

    for (auto& expr : tests) {
        std::cout << "Expression: " << expr << std::endl;
        try {
            Parser parser(expr);
            Tree tree = parser.parse();
            std::cout << "Tree: ";
            tree.print();
            std::cout << "Result: " << tree.root->eval() << std::endl;
        }
        catch (std::exception& e) {
            std::cout << "ERROR: " << e.what() << std::endl;
        }
        std::cout << "--------------------------------\n";
    }
    return 0;
}
