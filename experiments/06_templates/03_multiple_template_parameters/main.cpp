#include <array>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <type_traits>

// =============================================================
// TEMPLATE 1: MULTIPLE TYPE PARAMETERS
// =============================================================

template <typename T, typename U>
auto add_mixed(T a, U b)
{
    return a + b;
}


// =============================================================
// TEMPLATE 2: DECLTYPE RETURN TYPE
// =============================================================

template <typename T, typename U>
auto multiply_mixed(T a, U b) -> decltype(a * b)
{
    return a * b;
}


// =============================================================
// TEMPLATE 3: EXPLICIT RESULT TYPE
// =============================================================

template <typename Result, typename T, typename U>
Result convert_and_add(T a, U b)
{
    return static_cast<Result>(a + b);
}


// =============================================================
// TEMPLATE 4: NON-TYPE TEMPLATE PARAMETER
// =============================================================

template <int Factor, typename T>
T scale_by(T value)
{
    return static_cast<T>(value * Factor);
}


// =============================================================
// TEMPLATE 5: GENERIC ARRAY TOTAL
// =============================================================

template <typename T, std::size_t N>
T calculate_array_total(const std::array<T, N>& values)
{
    return std::accumulate(
        values.begin(),
        values.end(),
        T{}
    );
}


// =============================================================
// TEMPLATE 6: CREATE FIXED-SIZE ARRAY
// =============================================================

template <typename T, std::size_t N>
std::array<T, N> create_filled_array(T value)
{
    std::array<T, N> result{};

    result.fill(value);

    return result;
}


// =============================================================
// TEMPLATE 7: GRAPHFORGE WEIGHTED SCORE
// =============================================================

template <typename DegreeType, typename WeightType>
auto calculate_weighted_score(
    DegreeType degree,
    WeightType weight)
{
    return degree * weight;
}


// =============================================================
// TEMPLATE 8: GRAPHFORGE COMPILE-TIME DEGREE SCALING
// =============================================================

template <int Scale, typename T>
T scale_degree(T degree)
{
    return static_cast<T>(degree * Scale);
}


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // EXPERIMENT 1: MULTIPLE TYPE PARAMETERS
    // =========================================================

    std::cout << "\n=== MULTIPLE TYPE PARAMETERS ===\n";

    std::cout << "Integer + double: "
              << add_mixed(10, 2.5) << '\n';

    std::cout << "Float + double: "
              << add_mixed(2.5f, 1.25) << '\n';


    // =========================================================
    // EXPERIMENT 2: RETURN TYPE DEDUCTION
    // =========================================================

    std::cout << "\n=== RETURN TYPE DEDUCTION ===\n";

    const auto mixed_product = multiply_mixed(5, 2.5);

    static_assert(
        std::is_same_v<decltype(mixed_product), const double>
    );

    std::cout << "Mixed multiplication: "
              << mixed_product << '\n';


    // =========================================================
    // EXPERIMENT 3: EXPLICIT TEMPLATE ARGUMENTS
    // =========================================================

    std::cout << "\n=== EXPLICIT TEMPLATE ARGUMENTS ===\n";

    const auto explicit_result = add_mixed<double>(10, 2.5);

    std::cout << "Explicit first parameter: "
              << explicit_result << '\n';

    const auto converted_result =
        convert_and_add<double>(10, 2.5);

    std::cout << "Explicit result type: "
              << converted_result << '\n';


    // =========================================================
    // EXPERIMENT 4: NON-TYPE TEMPLATE PARAMETER
    // =========================================================

    std::cout << "\n=== NON-TYPE TEMPLATE PARAMETER ===\n";

    std::cout << "Integer scaling: "
              << scale_by<3>(5) << '\n';

    std::cout << "Double scaling: "
              << scale_by<4>(2.5) << '\n';


    // =========================================================
    // EXPERIMENT 5: ARRAY EXTENT DEDUCTION
    // =========================================================

    std::cout << "\n=== ARRAY EXTENT DEDUCTION ===\n";

    const std::array<int, 8> degrees{
        2, 3, 3, 3, 3, 3, 2, 1
    };

    const std::array<double, 4> weights{
        0.5, 1.2, 0.8, 2.0
    };

    std::cout << "Total degree: "
              << calculate_array_total(degrees) << '\n';

    std::cout << "Total weight: "
              << calculate_array_total(weights) << '\n';


    // =========================================================
    // EXPERIMENT 6: FIXED-SIZE ARRAY GENERATION
    // =========================================================

    std::cout << "\n=== FIXED-SIZE ARRAY GENERATION ===\n";

    const auto buffer = create_filled_array<int, 5>(7);

    std::cout << "Array size: "
              << buffer.size() << '\n';

    std::cout << "Array elements: ";

    for (const int value : buffer)
    {
        std::cout << value << ' ';
    }

    std::cout << '\n';


    // =========================================================
    // EXPERIMENT 7: GRAPHFORGE WEIGHTED SCORE
    // =========================================================

    std::cout << "\n=== GRAPHFORGE WEIGHTED SCORE ===\n";

    const auto score = calculate_weighted_score(5, 1.25);

    std::cout << "Weighted degree score: "
              << score << '\n';


    // =========================================================
    // EXPERIMENT 8: GRAPHFORGE COMPILE-TIME SCALING
    // =========================================================

    std::cout << "\n=== GRAPHFORGE COMPILE-TIME SCALING ===\n";

    std::cout << "Scaled integer degree: "
              << scale_degree<10>(3) << '\n';

    std::cout << "Scaled double degree: "
              << scale_degree<5>(2.5) << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}