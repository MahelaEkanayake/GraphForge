#include <iostream>
#include <string>
#include <concepts>
#include <type_traits>
#include <cstddef>
#include <vector>


// ============================================================
// 1. CUSTOM NUMERIC CONCEPT
// ============================================================

template <typename T>
concept Numeric =
    std::is_arithmetic_v<T> &&
    !std::same_as<std::remove_cv_t<T>, bool>;


// ============================================================
// 2. CONSTRAINED MATHEMATICAL FUNCTIONS
// ============================================================

template <Numeric T>
constexpr T calculate_square(T value)
{
    return value * value;
}

template <std::integral T>
constexpr T add_integral(T a, T b)
{
    return a + b;
}

template <std::floating_point T>
constexpr T calculate_average(T a, T b)
{
    return (a + b) / 2;
}


// ============================================================
// 3. REQUIRES CLAUSE
// ============================================================

template <typename T>
requires Numeric<T>
double normalize_value(T value)
{
    return static_cast<double>(value);
}


// ============================================================
// 4. CONSTRAINED OVERLOADS
// ============================================================

template <std::integral T>
void describe_number(T value)
{
    std::cout << "Integer value: "
              << value << '\n';
}

template <std::floating_point T>
void describe_number(T value)
{
    std::cout << "Floating-point value: "
              << value << '\n';
}


// ============================================================
// 5. SIMPLE REQUIREMENT
// ============================================================

template <typename T>
concept Addable = requires(const T& a, const T& b)
{
    a + b;
};


// ============================================================
// 6. FUNCTION USING ADDABLE CONCEPT
// ============================================================

template <Addable T>
auto add_values(const T& a, const T& b)
{
    return a + b;
}


// ============================================================
// 7. GRAPHFORGE METRIC TYPE
// ============================================================

struct DegreeMetric
{
    using value_type = std::size_t;

    std::size_t degree;

    double get_value() const
    {
        return static_cast<double>(degree);
    }
};


// ============================================================
// 8. GRAPH METRIC CONCEPT
// ============================================================

template <typename T>
concept GraphMetric = requires(const T& metric)
{
    // Type requirement
    typename T::value_type;

    // Compound requirement
    {
        metric.get_value()
    } -> std::convertible_to<double>;

    // Nested requirement
    requires std::is_arithmetic_v<typename T::value_type>;
};


// ============================================================
// 9. CONSTRAINED GRAPH METRIC PROCESSOR
// ============================================================

template <GraphMetric T>
double process_graph_metric(const T& metric)
{
    return metric.get_value();
}


// ============================================================
// 10. GRAPHFORGE NODE
// ============================================================

struct GraphNode
{
    int id;
    std::size_t degree;
};


// ============================================================
// 11. NODE-LIKE CONCEPT
// ============================================================

template <typename T>
concept NodeLike = requires(const T& node)
{
    {
        node.id
    } -> std::convertible_to<int>;

    {
        node.degree
    } -> std::convertible_to<std::size_t>;
};


// ============================================================
// 12. CONSTRAINED NODE PROCESSOR
// ============================================================

template <NodeLike T>
void display_node(const T& node)
{
    std::cout << "Node ID: "
              << node.id
              << " | Degree: "
              << node.degree
              << '\n';
}


// ============================================================
// 13. ABBREVIATED FUNCTION TEMPLATE
// ============================================================

void report_numeric(Numeric auto value)
{
    std::cout << "Numeric value: "
              << value << '\n';
}


// ============================================================
// 14. COMPILE-TIME VALIDATION
// ============================================================

static_assert(Numeric<int>);
static_assert(Numeric<double>);
static_assert(!Numeric<bool>);
static_assert(!Numeric<std::string>);

static_assert(Addable<int>);
static_assert(Addable<std::string>);

static_assert(GraphMetric<DegreeMetric>);
static_assert(!GraphMetric<int>);

static_assert(NodeLike<GraphNode>);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: BUILT-IN AND CUSTOM CONCEPTS
    // --------------------------------------------------------

    std::cout << "=== BUILT-IN AND CUSTOM CONCEPTS ===\n";

    std::cout
        << "integral<int>: "
        << std::integral<int> << '\n';

    std::cout
        << "floating_point<double>: "
        << std::floating_point<double> << '\n';

    std::cout
        << "same_as<int, int>: "
        << std::same_as<int, int> << '\n';

    std::cout
        << "same_as<int, double>: "
        << std::same_as<int, double> << '\n';

    std::cout
        << "Numeric<int>: "
        << Numeric<int> << '\n';

    std::cout
        << "Numeric<double>: "
        << Numeric<double> << '\n';

    std::cout
        << "Numeric<bool>: "
        << Numeric<bool> << '\n';

    std::cout
        << "Numeric<string>: "
        << Numeric<std::string> << '\n';


    // --------------------------------------------------------
    // TEST 2: CONSTRAINED FUNCTIONS
    // --------------------------------------------------------

    std::cout << "\n=== CONSTRAINED FUNCTIONS ===\n";

    std::cout
        << "Integral addition: "
        << add_integral(10, 20) << '\n';

    std::cout
        << "Floating average: "
        << calculate_average(2.0, 4.0) << '\n';

    std::cout
        << "Square of 7: "
        << calculate_square(7) << '\n';

    std::cout
        << "Square of 1.5: "
        << calculate_square(1.5) << '\n';

    std::cout
        << "Normalized integer: "
        << normalize_value(8) << '\n';

    std::cout
        << "Normalized floating point: "
        << normalize_value(0.75) << '\n';


    // --------------------------------------------------------
    // TEST 3: CONSTRAINED OVERLOADING
    // --------------------------------------------------------

    std::cout << "\n=== CONSTRAINED OVERLOADING ===\n";

    describe_number(42);

    describe_number(3.14);


    // --------------------------------------------------------
    // TEST 4: REQUIRES EXPRESSION
    // --------------------------------------------------------

    std::cout << "\n=== REQUIRES EXPRESSION ===\n";

    std::cout
        << "Addable<int>: "
        << Addable<int> << '\n';

    std::cout
        << "Addable<string>: "
        << Addable<std::string> << '\n';

    std::cout
        << "Integer addition: "
        << add_values(10, 5) << '\n';

    std::cout
        << "String addition: "
        << add_values(
               std::string{"Graph"},
               std::string{"Forge"}
           )
        << '\n';


    // --------------------------------------------------------
    // TEST 5: GRAPHFORGE METRIC CONCEPT
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE METRIC CONCEPT ===\n";

    DegreeMetric metric{7};

    std::cout
        << "Degree metric value: "
        << process_graph_metric(metric)
        << '\n';


    // --------------------------------------------------------
    // TEST 6: GRAPHFORGE NODE CONCEPT
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE NODE CONCEPT ===\n";

    GraphNode node{
        5,
        7
    };

    display_node(node);


    // --------------------------------------------------------
    // TEST 7: ABBREVIATED FUNCTION TEMPLATE
    // --------------------------------------------------------

    std::cout << "\n=== ABBREVIATED FUNCTION TEMPLATE ===\n";

    report_numeric(100);

    report_numeric(0.625);


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}