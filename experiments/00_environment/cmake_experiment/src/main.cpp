#include <iostream>
#include "math.hpp"

int main()
{
    int a = 10;
    int b = 20;

    std::cout << "Addition: "
              << add(a, b) << '\n';

    std::cout << "Multiplication: "
              << multiply(a, b) << '\n';

    return 0;
}