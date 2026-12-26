#include <cstdint>
#include <iostream>
#include <limits>

int main() {

    std::cout << std::boolalpha;

    // ==========================================
    // 1. Arithmetic Operators
    // ==========================================

    int a = 17;
    int b = 5;

    std::cout << "=== Arithmetic ===\n";

    std::cout << "Addition: " << a + b << '\n';
    std::cout << "Subtraction: " << a - b << '\n';
    std::cout << "Multiplication: " << a * b << '\n';
    std::cout << "Integer division: " << a / b << '\n';
    std::cout << "Remainder: " << a % b << '\n';

    std::cout << "Floating-point division: "
              << static_cast<double>(a) / b << '\n';


    // ==========================================
    // 2. Assignment Operators
    // ==========================================

    int value = 10;

    value += 5;
    value -= 2;
    value *= 3;
    value /= 2;

    std::cout << "\n=== Assignment ===\n";
    std::cout << "Final value: " << value << '\n';


    // ==========================================
    // 3. Comparison Operators
    // ==========================================

    std::cout << "\n=== Comparison ===\n";

    std::cout << "a == b: " << (a == b) << '\n';
    std::cout << "a != b: " << (a != b) << '\n';
    std::cout << "a > b: " << (a > b) << '\n';
    std::cout << "a < b: " << (a < b) << '\n';


    // ==========================================
    // 4. Logical Operators
    // ==========================================

    bool condition1 = true;
    bool condition2 = false;

    std::cout << "\n=== Logical ===\n";

    std::cout << "AND: " << (condition1 && condition2) << '\n';
    std::cout << "OR: " << (condition1 || condition2) << '\n';
    std::cout << "NOT: " << (!condition1) << '\n';


    // ==========================================
    // 5. Bitwise Operators
    // ==========================================

    std::uint32_t x = 12;
    std::uint32_t y = 10;

    std::cout << "\n=== Bitwise ===\n";

    std::cout << "AND: " << (x & y) << '\n';
    std::cout << "OR: " << (x | y) << '\n';
    std::cout << "XOR: " << (x ^ y) << '\n';
    std::cout << "NOT: " << (~x) << '\n';


    // ==========================================
    // 6. Bit Shifting
    // ==========================================

    std::uint32_t number = 5;

    std::cout << "\n=== Bit Shifting ===\n";

    std::cout << "Original: " << number << '\n';
    std::cout << "Left shift: " << (number << 1) << '\n';
    std::cout << "Right shift: " << (number >> 1) << '\n';


    // ==========================================
    // 7. Increment and Decrement
    // ==========================================

    int counter = 10;

    std::cout << "\n=== Increment ===\n";

    std::cout << "Initial: " << counter << '\n';
    std::cout << "Prefix: " << ++counter << '\n';
    std::cout << "Postfix: " << counter++ << '\n';
    std::cout << "Final: " << counter << '\n';


    // ==========================================
    // 8. Operator Precedence
    // ==========================================

    int precedence1 = 10 + 5 * 2;
    int precedence2 = (10 + 5) * 2;

    std::cout << "\n=== Precedence ===\n";

    std::cout << "Without parentheses: "
              << precedence1 << '\n';

    std::cout << "With parentheses: "
              << precedence2 << '\n';


    // ==========================================
    // 9. Unsigned Integer Overflow
    // ==========================================

    std::uint32_t maximum =
        std::numeric_limits<std::uint32_t>::max();

    std::cout << "\n=== Unsigned Overflow ===\n";

    std::cout << "Maximum uint32: " << maximum << '\n';
    std::cout << "Maximum + 1: "
              << (maximum + std::uint32_t{1}) << '\n';

    return 0;
}