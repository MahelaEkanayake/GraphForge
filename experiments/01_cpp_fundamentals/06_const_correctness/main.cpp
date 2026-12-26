#include <cstddef>
#include <iostream>

// Function declarations

void print_value(const int& value);

void modify_value(int& value);

void print_array(const int* array, std::size_t size);


int main() {

    // ==========================================
    // 1. Const Variables
    // ==========================================

    std::cout << "=== Const Variables ===\n";

    const int maximum_vertices = 1000000;

    std::cout << "Maximum vertices: "
              << maximum_vertices << '\n';


    // ==========================================
    // 2. Const References
    // ==========================================

    std::cout << "\n=== Const References ===\n";

    int value = 100;

    const int& reference = value;

    std::cout << "Original: " << value << '\n';
    std::cout << "Reference: " << reference << '\n';

    value = 200;

    std::cout << "After modifying original: "
              << reference << '\n';


    // ==========================================
    // 3. Pointer to Const
    // ==========================================

    std::cout << "\n=== Pointer to Const ===\n";

    int first = 10;
    int second = 20;

    const int* pointer_to_const = &first;

    std::cout << "Initial: " << *pointer_to_const << '\n';

    pointer_to_const = &second;

    std::cout << "After reassignment: "
              << *pointer_to_const << '\n';


    // ==========================================
    // 4. Const Pointer
    // ==========================================

    std::cout << "\n=== Const Pointer ===\n";

    int number = 50;

    int* const const_pointer = &number;

    *const_pointer = 100;

    std::cout << "Modified value: "
              << number << '\n';


    // ==========================================
    // 5. Const Pointer to Const
    // ==========================================

    std::cout << "\n=== Const Pointer to Const ===\n";

    int another_number = 500;

    const int* const fully_const_pointer = &another_number;

    std::cout << "Value: "
              << *fully_const_pointer << '\n';


    // ==========================================
    // 6. Const Reference Function
    // ==========================================

    std::cout << "\n=== Const Reference Function ===\n";

    int function_value = 100;

    print_value(function_value);

    std::cout << "Original remains: "
              << function_value << '\n';


    // ==========================================
    // 7. Modifiable Reference Function
    // ==========================================

    std::cout << "\n=== Modifiable Reference Function ===\n";

    modify_value(function_value);

    std::cout << "Original after modification: "
              << function_value << '\n';


    // ==========================================
    // 8. Read-Only Array Access
    // ==========================================

    std::cout << "\n=== Read-Only Array Access ===\n";

    int vertices[] = {10, 20, 30, 40, 50};

    print_array(vertices, 5);

    return 0;
}


// ==========================================
// Function Definitions
// ==========================================

void print_value(const int& value) {

    std::cout << "Read-only value: " << value << '\n';
}


void modify_value(int& value) {

    value = 999;

    std::cout << "Modified value: " << value << '\n';
}


void print_array(const int* array, std::size_t size) {

    for (std::size_t i = 0; i < size; ++i) {

        std::cout << array[i] << " ";
    }

    std::cout << '\n';
}