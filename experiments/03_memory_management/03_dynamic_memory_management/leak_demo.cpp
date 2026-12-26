#include <iostream>

int main()
{
    int* leaked_memory = new int[1000];

    leaked_memory[0] = 42;

    std::cout << "Allocated memory: "
              << leaked_memory[0] << '\n';

    // Intentionally missing delete[].
    // This is a memory leak.

    return 0;
}