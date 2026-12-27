#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

// =============================================================
// TEMPLATE 1: GENERIC ADDITION
// =============================================================

template <typename T>
T add(T a, T b)
{
    return a + b;
}


// =============================================================
// TEMPLATE 2: GENERIC MULTIPLICATION
// =============================================================

template <typename T>
T multiply(T a, T b)
{
    return a * b;
}


// =============================================================
// TEMPLATE 3: GENERIC MAXIMUM
// =============================================================

template <typename T>
T maximum(T a, T b)
{
    return (a > b) ? a : b;
}


// =============================================================
// TEMPLATE 4: GENERIC DISPLAY
// =============================================================

template <typename T>
void display(const T& value)
{
    std::cout << value << '\n';
}


// =============================================================
// TEMPLATE 5: GRAPHFORGE GENERIC TOTAL
// =============================================================

template <typename T>
T calculate_total(const std::vector<T>& values)
{
    T total{};

    for (const T& value : values)
    {
        total += value;
    }

    return total;
}


// =============================================================
// TEMPLATE 6: GRAPHFORGE GENERIC SCALING
// =============================================================

template <typename T>
T scale_value(T value, T scale)
{
    return value * scale;
}


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // EXPERIMENT 1: GENERIC ADDITION
    // =========================================================

    std::cout << "\n=== GENERIC ADDITION ===\n";

    std::cout << "Integer: "
              << add(10, 20) << '\n';

    std::cout << "Float: "
              << add(1.5f, 2.5f) << '\n';

    std::cout << "Double: "
              << add(2.5, 3.5) << '\n';

    std::cout << "String: "
              << add(
                  std::string("Graph"),
                  std::string("Forge")
              ) << '\n';


    // =========================================================
    // EXPERIMENT 2: GENERIC MULTIPLICATION
    // =========================================================

    std::cout << "\n=== GENERIC MULTIPLICATION ===\n";

    std::cout << "Integer: "
              << multiply(5, 4) << '\n';

    std::cout << "Float: "
              << multiply(2.0f, 3.0f) << '\n';

    std::cout << "Double: "
              << multiply(2.5, 4.0) << '\n';


    // =========================================================
    // EXPERIMENT 3: GENERIC MAXIMUM
    // =========================================================

    std::cout << "\n=== GENERIC MAXIMUM ===\n";

    std::cout << "Integer maximum: "
              << maximum(10, 30) << '\n';

    std::cout << "Double maximum: "
              << maximum(4.5, 2.5) << '\n';

    std::cout << "String maximum: "
              << maximum(
                  std::string("Graph"),
                  std::string("Forge")
              ) << '\n';


    // =========================================================
    // EXPERIMENT 4: GENERIC DISPLAY
    // =========================================================

    std::cout << "\n=== GENERIC DISPLAY ===\n";

    display(100);

    display(3.14159);

    display(std::string("GraphForge"));

    display(true);


    // =========================================================
    // EXPERIMENT 5: EXPLICIT TEMPLATE ARGUMENTS
    // =========================================================

    std::cout << "\n=== EXPLICIT TEMPLATE ARGUMENTS ===\n";

    const auto integer_result = add(10, 20);

    const auto double_result = add<double>(10, 20);

    std::cout << "Deduction result: "
              << integer_result << '\n';

    std::cout << "Explicit double result: "
              << double_result << '\n';

    static_assert(
        std::is_same_v<decltype(integer_result), const int>
    );

    static_assert(
        std::is_same_v<decltype(double_result), const double>
    );


    // =========================================================
    // EXPERIMENT 6: GRAPHFORGE INTEGER TOTAL
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: INTEGER DEGREE TOTAL ===\n";

    const std::vector<int> degrees{
        2, 3, 3, 3, 3, 3, 2, 1
    };

    std::cout << "Total degree: "
              << calculate_total(degrees) << '\n';


    // =========================================================
    // EXPERIMENT 7: GRAPHFORGE DOUBLE TOTAL
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: DOUBLE SCORE TOTAL ===\n";

    const std::vector<double> scores{
        20.0, 30.0, 30.0, 30.0,
        30.0, 30.0, 20.0, 10.0
    };

    std::cout << "Total score: "
              << calculate_total(scores) << '\n';


    // =========================================================
    // EXPERIMENT 8: GRAPHFORGE GENERIC SCALING
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: GENERIC SCALING ===\n";

    std::cout << "Integer degree scaling: "
              << scale_value(5, 2) << '\n';

    std::cout << "Double score scaling: "
              << scale_value(2.5, 1.5) << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}