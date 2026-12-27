#include <iostream>
#include <array>
#include <tuple>
#include <utility>
#include <type_traits>
#include <cstddef>
#include <string>


// ============================================================
// 1. CLASSIC TEMPLATE METAPROGRAMMING: FACTORIAL
// ============================================================

template <std::size_t N>
struct Factorial
{
    static constexpr unsigned long long value =
        N * Factorial<N - 1>::value;
};

// Base-case specialization
template <>
struct Factorial<0>
{
    static constexpr unsigned long long value = 1;
};


// ============================================================
// 2. MODERN COMPILE-TIME COMPUTATION: CONSTEXPR
// ============================================================

constexpr unsigned long long factorial_constexpr(std::size_t n)
{
    return n <= 1
        ? 1
        : n * factorial_constexpr(n - 1);
}

constexpr int square_constexpr(int value)
{
    return value * value;
}


// ============================================================
// 3. IMMEDIATE FUNCTION: CONSTEVAL
// ============================================================

consteval std::size_t make_node_key(std::size_t node_id)
{
    return node_id * 100 + 5;
}


// ============================================================
// 4. INTEGER SEQUENCE PRINTING
// ============================================================

template <typename T, T... Values>
void print_integer_sequence(std::integer_sequence<T, Values...>)
{
    std::cout << "Sequence size: "
              << sizeof...(Values) << '\n';

    std::cout << "Values: ";

    ((std::cout << Values << ' '), ...);

    std::cout << '\n';
}


// ============================================================
// 5. INDEX SEQUENCE PRINTING
// ============================================================

template <std::size_t... Indices>
void print_indices(std::index_sequence<Indices...>)
{
    std::cout << "Index count: "
              << sizeof...(Indices) << '\n';

    std::cout << "Indices: ";

    ((std::cout << Indices << ' '), ...);

    std::cout << '\n';
}


// ============================================================
// 6. GENERIC TUPLE EXPANSION
// ============================================================

template <typename Tuple, std::size_t... Indices>
void print_tuple_impl(
    const Tuple& values,
    std::index_sequence<Indices...>)
{
    ((std::cout << std::get<Indices>(values) << ' '), ...);
}

template <typename... Types>
void print_tuple(const std::tuple<Types...>& values)
{
    print_tuple_impl(
        values,
        std::index_sequence_for<Types...>{}
    );
}


// ============================================================
// 7. GRAPHFORGE COMPILE-TIME NODE ID GENERATOR
// ============================================================

template <std::size_t... Indices>
constexpr auto make_node_ids(std::index_sequence<Indices...>)
{
    return std::array<std::size_t, sizeof...(Indices)>{
        Indices...
    };
}


// ============================================================
// 8. COMPILE-TIME VALIDATION
// ============================================================

static_assert(Factorial<5>::value == 120);

static_assert(Factorial<10>::value == 3628800);

static_assert(factorial_constexpr(5) == 120);

static_assert(square_constexpr(7) == 49);

constexpr std::size_t compile_time_node_key = make_node_key(7);

static_assert(compile_time_node_key == 705);

constexpr auto generated_node_ids =
    make_node_ids(std::make_index_sequence<8>{});

static_assert(generated_node_ids.size() == 8);

static_assert(generated_node_ids[0] == 0);

static_assert(generated_node_ids[7] == 7);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: TEMPLATE METAPROGRAMMING
    // --------------------------------------------------------

    std::cout << "=== TEMPLATE METAPROGRAMMING ===\n";

    std::cout
        << "Factorial<5>: "
        << Factorial<5>::value << '\n';

    std::cout
        << "Factorial<10>: "
        << Factorial<10>::value << '\n';

    std::cout
        << "Compile-time factorial(5): "
        << factorial_constexpr(5) << '\n';


    // --------------------------------------------------------
    // TEST 2: CONSTEXPR AND CONSTEVAL
    // --------------------------------------------------------

    std::cout << "\n=== CONSTEXPR VS CONSTEVAL ===\n";

    constexpr int compile_time_square = square_constexpr(7);

    std::cout
        << "constexpr square at compile time: "
        << compile_time_square << '\n';

    int runtime_input = 6;

    int runtime_square = square_constexpr(runtime_input);

    std::cout
        << "constexpr square at runtime: "
        << runtime_square << '\n';

    std::cout
        << "consteval node key: "
        << compile_time_node_key << '\n';


    // --------------------------------------------------------
    // TEST 3: INTEGER SEQUENCES
    // --------------------------------------------------------

    std::cout << "\n=== INTEGER SEQUENCE ===\n";

    print_integer_sequence(
        std::integer_sequence<int, 2, 4, 6, 8>{}
    );

    std::cout << "Generated index sequence:\n";

    print_indices(std::make_index_sequence<5>{});


    // --------------------------------------------------------
    // TEST 4: TUPLE EXPANSION
    // --------------------------------------------------------

    std::cout << "\n=== TUPLE EXPANSION ===\n";

    auto graph_configuration = std::make_tuple(
        8,
        std::size_t{10},
        0.75
    );

    std::cout << "Graph configuration: ";

    print_tuple(graph_configuration);

    std::cout << '\n';

    std::cout
        << "Graph configuration elements: "
        << std::tuple_size_v<decltype(graph_configuration)>
        << '\n';


    // --------------------------------------------------------
    // TEST 5: GRAPHFORGE COMPILE-TIME NODE IDS
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE COMPILE-TIME NODE IDS ===\n";

    std::cout
        << "Node count: "
        << generated_node_ids.size() << '\n';

    std::cout << "Generated node IDs: ";

    for (std::size_t node_id : generated_node_ids)
    {
        std::cout << node_id << ' ';
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // TEST 6: COMPILE-TIME VALIDATION
    // --------------------------------------------------------

    std::cout << "\n=== COMPILE-TIME VALIDATION ===\n";

    std::cout
        << "Factorial validation: "
        << (Factorial<5>::value == 120) << '\n';

    std::cout
        << "Node ID validation: "
        << (
            generated_node_ids[0] == 0 &&
            generated_node_ids[7] == 7
        )
        << '\n';

    std::cout
        << "Index sequence count: "
        << std::tuple_size_v<
               decltype(generated_node_ids)
           >
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}