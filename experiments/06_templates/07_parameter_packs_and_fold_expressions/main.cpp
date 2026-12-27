#include <iostream>
#include <string>

// ============================================================
// 1. BINARY FOLD: SUM
// ============================================================

template <typename... Values>
constexpr auto sum_values(const Values&... values)
{
    return (0 + ... + values);
}


// ============================================================
// 2. BINARY FOLD: PRODUCT
// ============================================================

template <typename... Values>
constexpr auto product_values(const Values&... values)
{
    return (1 * ... * values);
}


// ============================================================
// 3. LOGICAL FOLD EXPRESSIONS
// ============================================================

template <typename... Values>
constexpr bool all_true(const Values&... values)
{
    return (true && ... && static_cast<bool>(values));
}

template <typename... Values>
constexpr bool any_true(const Values&... values)
{
    return (false || ... || static_cast<bool>(values));
}


// ============================================================
// 4. UNARY LEFT FOLD
// ============================================================

template <typename... Values>
constexpr auto unary_left_subtract(const Values&... values)
{
    static_assert(sizeof...(Values) > 0,
                  "At least one argument is required");

    return (... - values);
}


// ============================================================
// 5. UNARY RIGHT FOLD
// ============================================================

template <typename... Values>
constexpr auto unary_right_subtract(const Values&... values)
{
    static_assert(sizeof...(Values) > 0,
                  "At least one argument is required");

    return (values - ...);
}


// ============================================================
// 6. BINARY LEFT FOLD
// ============================================================

template <typename... Values>
constexpr auto binary_left_subtract(const Values&... values)
{
    return (100 - ... - values);
}


// ============================================================
// 7. BINARY RIGHT FOLD
// ============================================================

template <typename... Values>
constexpr auto binary_right_subtract(const Values&... values)
{
    return (values - ... - 100);
}


// ============================================================
// 8. COMMA FOLD: PRINT VALUES
// ============================================================

template <typename... Values>
void print_values(const Values&... values)
{
    ((std::cout << values << ' '), ...);
}


// ============================================================
// 9. GRAPHFORGE NODE DEGREE AGGREGATION
// ============================================================

template <typename... Degrees>
constexpr auto calculate_total_degree(const Degrees&... degrees)
{
    return (0 + ... + degrees);
}


// ============================================================
// 10. GRAPHFORGE GENERIC EVENT LOGGER
// ============================================================

template <typename... Fields>
void log_event(const std::string& event_name,
               const Fields&... fields)
{
    std::cout << "Event: " << event_name
              << " | Fields: ";

    print_values(fields...);

    std::cout << '\n';
}


// ============================================================
// COMPILE-TIME VALIDATION
// ============================================================

static_assert(sum_values(10, 20, 30) == 60);
static_assert(sum_values() == 0);

static_assert(product_values(2, 3, 4) == 24);
static_assert(product_values() == 1);

static_assert(all_true(true, true, true));
static_assert(!all_true(true, false, true));
static_assert(all_true());

static_assert(any_true(false, false, true));
static_assert(!any_true(false, false));
static_assert(!any_true());


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;

    // --------------------------------------------------------
    // UNARY AND BINARY FOLD: BASIC OPERATIONS
    // --------------------------------------------------------

    std::cout << "=== FOLD EXPRESSION BASICS ===\n";

    std::cout << "Sum: "
              << sum_values(10, 20, 30) << '\n';

    std::cout << "Product: "
              << product_values(2, 3, 4, 5) << '\n';

    std::cout << "Empty sum: "
              << sum_values() << '\n';

    std::cout << "Empty product: "
              << product_values() << '\n';


    // --------------------------------------------------------
    // LOGICAL FOLD EXPRESSIONS
    // --------------------------------------------------------

    std::cout << "\n=== LOGICAL FOLD EXPRESSIONS ===\n";

    std::cout << "All true: "
              << all_true(true, true, true) << '\n';

    std::cout << "All true with false: "
              << all_true(true, false, true) << '\n';

    std::cout << "Any true: "
              << any_true(false, false, true) << '\n';

    std::cout << "Any true with all false: "
              << any_true(false, false) << '\n';

    std::cout << "All true (empty pack): "
              << all_true() << '\n';

    std::cout << "Any true (empty pack): "
              << any_true() << '\n';


    // --------------------------------------------------------
    // UNARY LEFT AND RIGHT FOLDS
    // --------------------------------------------------------

    std::cout << "\n=== UNARY FOLD DIRECTIONS ===\n";

    std::cout << "Unary left subtraction: "
              << unary_left_subtract(10, 3, 2) << '\n';

    std::cout << "Unary right subtraction: "
              << unary_right_subtract(10, 3, 2) << '\n';


    // --------------------------------------------------------
    // BINARY LEFT AND RIGHT FOLDS
    // --------------------------------------------------------

    std::cout << "\n=== BINARY FOLD DIRECTIONS ===\n";

    std::cout << "Binary left subtraction: "
              << binary_left_subtract(10, 3, 2) << '\n';

    std::cout << "Binary right subtraction: "
              << binary_right_subtract(10, 3, 2) << '\n';

    std::cout << "Binary left with empty pack: "
              << binary_left_subtract() << '\n';

    std::cout << "Binary right with empty pack: "
              << binary_right_subtract() << '\n';


    // --------------------------------------------------------
    // COMMA FOLD
    // --------------------------------------------------------

    std::cout << "\n=== PARAMETER PACK EXPANSION ===\n";

    std::cout << "Integer values: ";
    print_values(10, 20, 30, 40);
    std::cout << '\n';

    std::cout << "Mixed values: ";
    print_values(
        std::string{"GraphForge"},
        2026,
        3.14,
        true
    );
    std::cout << '\n';

    std::cout << "Empty values: ";
    print_values();
    std::cout << '\n';


    // --------------------------------------------------------
    // GRAPHFORGE NODE DEGREE AGGREGATION
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE NODE DEGREE AGGREGATION ===\n";

    constexpr auto total_degree = calculate_total_degree(
        2, 3, 3, 3, 3, 3, 2, 1
    );

    std::cout << "Total degree: "
              << total_degree << '\n';

    constexpr auto empty_degree = calculate_total_degree();

    std::cout << "Empty graph degree total: "
              << empty_degree << '\n';


    // --------------------------------------------------------
    // GRAPHFORGE EVENT LOGGER
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE EVENT LOGGER ===\n";

    log_event(
        "NODE_UPDATED",
        5,
        7,
        "degree changed"
    );

    log_event(
        "GRAPH_REBUILT",
        8,
        10,
        1
    );

    log_event("EMPTY_EVENT");


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}