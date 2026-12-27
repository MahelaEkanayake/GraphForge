#include <array>
#include <iostream>
#include <string>
#include <type_traits>

int main()
{
    // =========================================================
    // EXPERIMENT 1: EXPLICIT RETURN TYPE
    // =========================================================

    std::cout << "\n=== EXPLICIT RETURN TYPE ===\n";

    auto calculate_ratio = [](int numerator, int denominator) -> double
    {
        if (denominator == 0)
        {
            return 0.0;
        }

        return static_cast<double>(numerator) / denominator;
    };

    static_assert(
        std::is_same_v<
            decltype(calculate_ratio(5, 2)),
            double
        >
    );

    std::cout << "Ratio: "
              << calculate_ratio(5, 2) << '\n';


    // =========================================================
    // EXPERIMENT 2: MIXED RETURN EXPRESSIONS
    // =========================================================

    std::cout << "\n=== MIXED RETURN EXPRESSIONS ===\n";

    auto select_value = [](bool condition) -> double
    {
        if (condition)
        {
            return 10;
        }

        return 2.5;
    };

    std::cout << "Integer branch: "
              << select_value(true) << '\n';

    std::cout << "Double branch: "
              << select_value(false) << '\n';


    // =========================================================
    // EXPERIMENT 3: EXPLICIT STRING RETURN TYPE
    // =========================================================

    std::cout << "\n=== EXPLICIT STRING RETURN TYPE ===\n";

    auto describe_status = [](bool success) -> std::string
    {
        if (success)
        {
            return "Operation successful";
        }

        return "Operation failed";
    };

    std::cout << describe_status(true) << '\n';
    std::cout << describe_status(false) << '\n';


    // =========================================================
    // EXPERIMENT 4: EXPLICIT CONSTEXPR LAMBDA
    // =========================================================

    std::cout << "\n=== EXPLICIT CONSTEXPR LAMBDA ===\n";

    constexpr auto square = [](int value) constexpr -> int
    {
        return value * value;
    };

    static_assert(square(5) == 25);

    constexpr int square_result = square(6);

    std::cout << "Square of 5: "
              << square(5) << '\n';

    std::cout << "Square of 6: "
              << square_result << '\n';


    // =========================================================
    // EXPERIMENT 5: IMPLICIT CONSTEXPR LAMBDA
    // =========================================================

    std::cout << "\n=== IMPLICIT CONSTEXPR LAMBDA ===\n";

    constexpr auto cube = [](int value)
    {
        return value * value * value;
    };

    static_assert(cube(3) == 27);

    std::cout << "Cube of 3: "
              << cube(3) << '\n';


    // =========================================================
    // EXPERIMENT 6: CONSTEXPR GENERIC LAMBDA
    // =========================================================

    std::cout << "\n=== CONSTEXPR GENERIC LAMBDA ===\n";

    constexpr auto multiply = [](auto a, auto b)
    {
        return a * b;
    };

    static_assert(multiply(3, 4) == 12);
    static_assert(multiply(2.5, 2.0) == 5.0);

    std::cout << "Integer multiplication: "
              << multiply(3, 4) << '\n';

    std::cout << "Double multiplication: "
              << multiply(2.5, 2.0) << '\n';


    // =========================================================
    // EXPERIMENT 7: COMPILE-TIME FACTORIAL
    // =========================================================

    std::cout << "\n=== COMPILE-TIME FACTORIAL ===\n";

    constexpr auto factorial = [](int n) constexpr -> int
    {
        int result = 1;

        for (int i = 2; i <= n; ++i)
        {
            result *= i;
        }

        return result;
    };

    static_assert(factorial(5) == 120);

    std::array<int, factorial(4)> compile_time_array{};

    std::cout << "Factorial of 5: "
              << factorial(5) << '\n';

    std::cout << "Compile-time array size: "
              << compile_time_array.size() << '\n';


    // =========================================================
    // EXPERIMENT 8: CONSTEVAL LAMBDA
    // =========================================================

    std::cout << "\n=== CONSTEVAL LAMBDA ===\n";

    auto immediate_square = [](int value) consteval
    {
        return value * value;
    };

    constexpr int immediate_result = immediate_square(7);

    static_assert(immediate_result == 49);

    std::cout << "Compile-time square of 7: "
              << immediate_result << '\n';


    // =========================================================
    // EXPERIMENT 9: GRAPHFORGE COMPILE-TIME VALIDATION
    // =========================================================

    std::cout << "\n=== GRAPHFORGE COMPILE-TIME VALIDATION ===\n";

    constexpr int MAX_NODES = 1024;

    constexpr auto valid_node_id = [](int id)
    {
        return id >= 0 && id < MAX_NODES;
    };

    static_assert(valid_node_id(0));
    static_assert(valid_node_id(1023));
    static_assert(!valid_node_id(1024));
    static_assert(!valid_node_id(-1));

    std::cout << std::boolalpha;

    std::cout << "Node 0 valid: "
              << valid_node_id(0) << '\n';

    std::cout << "Node 1023 valid: "
              << valid_node_id(1023) << '\n';

    std::cout << "Node 1024 valid: "
              << valid_node_id(1024) << '\n';

    std::cout << "Node -1 valid: "
              << valid_node_id(-1) << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}