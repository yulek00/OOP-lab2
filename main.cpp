#include <iostream>
#include "thirteen.h"

int main() {
    try {
        Thirteen num("1A2");
        num.print(std::cout);
        std::cout << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
    return 0;
}