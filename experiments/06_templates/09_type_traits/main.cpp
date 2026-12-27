#include <iostream>
#include <string>
#include <type_traits>
#include <cstddef>
#include <cstdint>


// ============================================================
// 1. TYPE PROPERTY INSPECTION
// ============================================================

template <typename T>
void print_type_properties(const std::string& type_name)
{
    std::cout
        << type_name
        << ": integral=" << std::is_integral_v<T>
        << ", floating=" << std::is_floating_point_v<T>
        << ", arithmetic=" << std::is_arithmetic_v<T>
        << ", const=" << std::is_const_v<T>
        << ", reference=" << std::is_reference_v<T>
        << ", pointer=" << std::is_pointer_v<T>
        << ", array=" << std::is_array_v<T>
        << '\n';
}


// ============================================================
// 2. TYPE RELATIONSHIPS
// ============================================================

void test_type_relationships()
{
    std::cout << "=== TYPE RELATIONSHIPS ===\n";

    std::cout
        << "int and int are identical: "
        << std::is_same_v<int, int> << '\n';

    std::cout
        << "int and double are identical: "
        << std::is_same_v<int, double> << '\n';

    std::cout
        << "int convertible to double: "
        << std::is_convertible_v<int, double> << '\n';

    std::cout
        << "string convertible to int: "
        << std::is_convertible_v<std::string, int> << '\n';

    std::cout
        << "string constructible from const char*: "
        << std::is_constructible_v<std::string, const char*> << '\n';

    std::cout
        << "string nothrow move constructible: "
        << std::is_nothrow_move_constructible_v<std::string>
        << '\n';
}


// ============================================================
// 3. TYPE TRANSFORMATIONS
// ============================================================

void test_type_transformations()
{
    std::cout << "\n=== TYPE TRANSFORMATIONS ===\n";

    using ReferenceType = int&;

    using RemovedReference =
        std::remove_reference_t<ReferenceType>;

    std::cout
        << "remove_reference<int&> produces int: "
        << std::is_same_v<RemovedReference, int>
        << '\n';


    using ConstReferenceType = const double&;

    using RemovedCVReference =
        std::remove_cvref_t<ConstReferenceType>;

    std::cout
        << "remove_cvref<const double&> produces double: "
        << std::is_same_v<RemovedCVReference, double>
        << '\n';


    using ConstVolatileType = const volatile int;

    using RemovedCV =
        std::remove_cv_t<ConstVolatileType>;

    std::cout
        << "remove_cv<const volatile int> produces int: "
        << std::is_same_v<RemovedCV, int>
        << '\n';


    using DecayedReference = std::decay_t<const int&>;

    std::cout
        << "decay<const int&> produces int: "
        << std::is_same_v<DecayedReference, int>
        << '\n';


    using DecayedArray = std::decay_t<int[4]>;

    std::cout
        << "decay<int[4]> produces int*: "
        << std::is_same_v<DecayedArray, int*>
        << '\n';
}


// ============================================================
// 4. CONDITIONAL TYPE SELECTION
// ============================================================

template <typename T>
using accumulator_type =
    std::conditional_t<
        std::is_integral_v<T>,
        long long,
        double
    >;


void test_conditional_types()
{
    std::cout << "\n=== CONDITIONAL TYPE SELECTION ===\n";

    std::cout
        << "Integer accumulator selects long long: "
        << std::is_same_v<accumulator_type<int>, long long>
        << '\n';

    std::cout
        << "Floating accumulator selects double: "
        << std::is_same_v<accumulator_type<double>, double>
        << '\n';


    using CommonType = std::common_type_t<int, double>;

    std::cout
        << "Common type of int and double is double: "
        << std::is_same_v<CommonType, double>
        << '\n';
}


// ============================================================
// 5. GRAPHFORGE METRIC TYPE SELECTION
// ============================================================

template <typename T>
using metric_storage_type =
    std::conditional_t<
        std::is_integral_v<std::remove_cvref_t<T>>,
        std::int64_t,
        double
    >;


// ============================================================
// 6. GRAPHFORGE METRIC PROCESSOR
// ============================================================

template <typename T>
void process_graph_metric(const std::string& metric_name,
                          const T& value)
{
    using CleanType = std::remove_cvref_t<T>;

    std::cout << metric_name << ": ";

    if constexpr (std::is_integral_v<CleanType>)
    {
        std::cout << value
                  << " [integral metric]\n";
    }
    else if constexpr (std::is_floating_point_v<CleanType>)
    {
        std::cout << value
                  << " [floating-point metric]\n";
    }
    else
    {
        std::cout << "unsupported type\n";
    }
}


// ============================================================
// 7. GRAPHFORGE METRIC NORMALIZATION
// ============================================================

template <typename T>
double normalize_metric(const T& value)
{
    static_assert(
        std::is_arithmetic_v<std::remove_cvref_t<T>>,
        "GraphForge metrics must be numeric types"
    );

    return static_cast<double>(value);
}


// ============================================================
// 8. GRAPHFORGE NODE METRIC
// ============================================================

struct NodeMetric
{
    int node_id;
    std::size_t degree;
    double centrality;
};


// ============================================================
// COMPILE-TIME VALIDATION
// ============================================================

static_assert(std::is_integral_v<int>);
static_assert(std::is_floating_point_v<double>);

static_assert(
    std::is_same_v<std::remove_cvref_t<const int&>, int>
);

static_assert(
    std::is_same_v<metric_storage_type<int>, std::int64_t>
);

static_assert(
    std::is_same_v<metric_storage_type<double>, double>
);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: TYPE PROPERTY INSPECTION
    // --------------------------------------------------------

    std::cout << "=== TYPE PROPERTY INSPECTION ===\n";

    print_type_properties<int>("int");

    print_type_properties<const int>("const int");

    print_type_properties<double>("double");

    print_type_properties<int&>("int&");

    print_type_properties<int*>("int*");

    print_type_properties<int[4]>("int[4]");


    // --------------------------------------------------------
    // TEST 2: CONST REFERENCE BEHAVIOUR
    // --------------------------------------------------------

    std::cout << "\n=== CONST REFERENCE INSPECTION ===\n";

    std::cout
        << "const int& is const according to is_const: "
        << std::is_const_v<const int&>
        << '\n';

    std::cout
        << "remove_reference<const int&> is const: "
        << std::is_const_v<
               std::remove_reference_t<const int&>
           >
        << '\n';


    // --------------------------------------------------------
    // TEST 3: TYPE RELATIONSHIPS
    // --------------------------------------------------------

    test_type_relationships();


    // --------------------------------------------------------
    // TEST 4: TYPE TRANSFORMATIONS
    // --------------------------------------------------------

    test_type_transformations();


    // --------------------------------------------------------
    // TEST 5: CONDITIONAL TYPE SELECTION
    // --------------------------------------------------------

    test_conditional_types();


    // --------------------------------------------------------
    // TEST 6: GRAPHFORGE METRIC PROCESSING
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE METRIC PROCESSING ===\n";

    NodeMetric metric{
        5,
        7,
        0.875
    };

    process_graph_metric(
        "Node degree",
        metric.degree
    );

    process_graph_metric(
        "Node centrality",
        metric.centrality
    );

    process_graph_metric(
        "Node metadata",
        std::string{"GraphForge"}
    );


    // --------------------------------------------------------
    // TEST 7: METRIC NORMALIZATION
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE METRIC NORMALIZATION ===\n";

    double normalized_degree = normalize_metric(metric.degree);

    double normalized_centrality =
        normalize_metric(metric.centrality);

    std::cout
        << "Normalized degree: "
        << normalized_degree << '\n';

    std::cout
        << "Normalized centrality: "
        << normalized_centrality << '\n';


    // --------------------------------------------------------
    // TEST 8: STORAGE TYPE VALIDATION
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE STORAGE TYPE VALIDATION ===\n";

    std::cout
        << "Integer metric uses int64_t: "
        << std::is_same_v<
               metric_storage_type<int>,
               std::int64_t
           >
        << '\n';

    std::cout
        << "Floating metric uses double: "
        << std::is_same_v<
               metric_storage_type<double>,
               double
           >
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}