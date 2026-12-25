#include <iostream>

int calculate_a();
int calculate_b();

int main()
{
    std::cout << "A: " << calculate_a() << '\n';
    std::cout << "B: " << calculate_b() << '\n';

    return 0;
}