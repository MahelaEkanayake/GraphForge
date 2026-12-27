#include <iostream>
#include <string>
#include <cstddef>

// ============================================================
// 1. RECURSIVE VARIADIC PRINT FUNCTION
// ============================================================

// Base case
void print_all()
{
}

// Recursive case
template <typename First, typename... Rest>
void print_all(const First& first, const Rest&... rest)
{
    std::cout << first;

    if constexpr (sizeof...(Rest) > 0)
    {
        std::cout << " ";
    }

    print_all(rest...);
}


// ============================================================
// 2. VARIADIC TEMPLATE BASICS
// ============================================================

template <typename... Args>
void inspect_arguments(const Args&... args)
{
    std::cout << "Argument count: "
              << sizeof...(Args) << '\n';

    std::cout << "Arguments: ";

    print_all(args...);

    std::cout << '\n';
}


// ============================================================
// 3. COMPILE-TIME ARGUMENT COUNT
// ============================================================

template <typename... Args>
constexpr std::size_t argument_count(const Args&... args) noexcept
{
    return sizeof...(args);
}


// ============================================================
// 4. VARIADIC SUM FUNCTION
// ============================================================

// Base case
int sum_values()
{
    return 0;
}

// Recursive case
template <typename First, typename... Rest>
auto sum_values(const First& first, const Rest&... rest)
{
    return first + sum_values(rest...);
}


// ============================================================
// 5. GRAPHFORGE EVENT LOGGER
// ============================================================

template <typename... Fields>
void log_graph_event(const std::string& event_name,
                     const Fields&... fields)
{
    std::cout << "Event: " << event_name
              << " | Field count: " << sizeof...(Fields)
              << " | Fields: ";

    print_all(fields...);

    std::cout << '\n';
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << "=== VARIADIC TEMPLATE BASICS ===\n";

    inspect_arguments(10, 20, 30);

    inspect_arguments(
        std::string{"GraphForge"},
        2026,
        3.14,
        true
    );

    inspect_arguments();


    std::cout << "\n=== ARGUMENT COUNT ===\n";

    constexpr std::size_t count1 = argument_count(10, 20, 30);

    constexpr std::size_t count2 = argument_count(
        1,
        2.5,
        "GraphForge",
        true
    );

    constexpr std::size_t count3 = argument_count();

    std::cout << "Count 1: " << count1 << '\n';
    std::cout << "Count 2: " << count2 << '\n';
    std::cout << "Count 3: " << count3 << '\n';


    std::cout << "\n=== VARIADIC SUM ===\n";

    std::cout << "Integer sum: "
              << sum_values(10, 20, 30, 40) << '\n';

    std::cout << "Floating-point sum: "
              << sum_values(1.5, 2.5, 3.0) << '\n';

    std::cout << "Mixed-type sum: "
              << sum_values(10, 2.5, 3) << '\n';

    std::cout << "Empty sum: "
              << sum_values() << '\n';


    std::cout << "\n=== GRAPHFORGE EVENT LOGGER ===\n";

    log_graph_event(
        "NODE_UPDATED",
        5,
        7,
        "degree changed"
    );

    log_graph_event(
        "GRAPH_REBUILT",
        8,
        10,
        1
    );

    log_graph_event("EMPTY_EVENT");


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}