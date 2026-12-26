#include <iostream>

// ==========================================
// Function Declarations
// ==========================================

void modify_by_value(int value);

void modify_by_reference(int& value);

void modify_by_pointer(int* value);

void print_value(const int& value);


// ==========================================
// Main Function
// ==========================================

int main() {

    std::cout << "=== 1. Memory Address ===\n";

    int number = 100;

    std::cout << "Value: " << number << '\n';
    std::cout << "Address: " << &number << '\n';


    // ==========================================
    // 2. References
    // ==========================================

    std::cout << "\n=== 2. References ===\n";

    int& reference = number;

    std::cout << "Original: " << number << '\n';
    std::cout << "Reference: " << reference << '\n';

    reference = 200;

    std::cout << "After modification: " << number << '\n';


    // ==========================================
    // 3. Pointers
    // ==========================================

    std::cout << "\n=== 3. Pointers ===\n";

    int* pointer = &number;

    std::cout << "Pointer address: " << pointer << '\n';
    std::cout << "Dereferenced value: " << *pointer << '\n';

    *pointer = 300;

    std::cout << "After modification: " << number << '\n';


    // ==========================================
    // 4. Pointer Reassignment
    // ==========================================

    std::cout << "\n=== 4. Pointer Reassignment ===\n";

    int first = 10;
    int second = 20;

    pointer = &first;

    std::cout << "First: " << *pointer << '\n';

    pointer = &second;

    std::cout << "Second: " << *pointer << '\n';


    // ==========================================
    // 5. Null Pointer
    // ==========================================

    std::cout << "\n=== 5. Null Pointer ===\n";

    int* null_pointer = nullptr;

    if (null_pointer == nullptr) {
        std::cout << "Pointer is null\n";
    }


    // ==========================================
    // 6. Pass By Value
    // ==========================================

    std::cout << "\n=== 6. Pass By Value ===\n";

    int value1 = 10;

    modify_by_value(value1);

    std::cout << "Original value: " << value1 << '\n';


    // ==========================================
    // 7. Pass By Reference
    // ==========================================

    std::cout << "\n=== 7. Pass By Reference ===\n";

    int value2 = 10;

    modify_by_reference(value2);

    std::cout << "Original value: " << value2 << '\n';


    // ==========================================
    // 8. Pass By Pointer
    // ==========================================

    std::cout << "\n=== 8. Pass By Pointer ===\n";

    int value3 = 10;

    modify_by_pointer(&value3);

    std::cout << "Original value: " << value3 << '\n';


    // ==========================================
    // 9. Const Reference
    // ==========================================

    std::cout << "\n=== 9. Const Reference ===\n";

    int value4 = 500;

    print_value(value4);

    std::cout << "Original remains: " << value4 << '\n';


    return 0;
}


// ==========================================
// Function Definitions
// ==========================================

void modify_by_value(int value) {

    value = 100;

    std::cout << "Local copy: " << value << '\n';
}


void modify_by_reference(int& value) {

    value = 100;

    std::cout << "Modified through reference: "
              << value << '\n';
}


void modify_by_pointer(int* value) {

    if (value != nullptr) {

        *value = 100;

        std::cout << "Modified through pointer: "
                  << *value << '\n';
    }
}


void print_value(const int& value) {

    std::cout << "Read-only value: " << value << '\n';
}