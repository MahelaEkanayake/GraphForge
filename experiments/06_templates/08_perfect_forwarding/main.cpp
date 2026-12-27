#include <iostream>
#include <string>
#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <cstddef>


// ============================================================
// 1. PROCESS FUNCTION OVERLOADS
// ============================================================

void process(int& value)
{
    std::cout << "process(int&) - lvalue: "
              << value << '\n';
}

void process(const int& value)
{
    std::cout << "process(const int&) - const lvalue: "
              << value << '\n';
}

void process(int&& value)
{
    std::cout << "process(int&&) - rvalue: "
              << value << '\n';
}


// ============================================================
// 2. NAIVE FORWARDING
// ============================================================

template <typename T>
void naive_wrapper(T&& value)
{
    std::cout << "Naive wrapper: ";

    // Named variable value is always an lvalue expression.
    process(value);
}


// ============================================================
// 3. PERFECT FORWARDING
// ============================================================

template <typename T>
void perfect_wrapper(T&& value)
{
    std::cout << "Perfect wrapper: ";

    process(std::forward<T>(value));
}


// ============================================================
// 4. INSPECT TEMPLATE ARGUMENT DEDUCTION
// ============================================================

template <typename T>
void inspect_deduction(T&& value)
{
    // Prevent unused parameter warnings.
    static_cast<void>(value);

    std::cout << "Deduction result: ";

    if constexpr (std::is_lvalue_reference_v<T>)
    {
        std::cout << "T is an lvalue reference";
    }
    else
    {
        std::cout << "T is not an lvalue reference";
    }

    using UnderlyingType = std::remove_reference_t<T>;

    if constexpr (std::is_const_v<UnderlyingType>)
    {
        std::cout << " | underlying type is const";
    }
    else
    {
        std::cout << " | underlying type is non-const";
    }

    std::cout << '\n';
}


// ============================================================
// 5. GENERIC GRAPH OPERATION INVOCATION
// ============================================================

template <typename Callable, typename... Args>
decltype(auto) invoke_graph_operation(
    Callable&& callable,
    Args&&... args)
{
    return std::forward<Callable>(callable)(
        std::forward<Args>(args)...
    );
}


// ============================================================
// 6. GENERIC GRAPH OBJECT
// ============================================================

struct GraphNode
{
    int id;
    std::string label;

    GraphNode(int node_id, std::string node_label)
        : id(node_id),
          label(std::move(node_label))
    {
        std::cout << "GraphNode constructed\n";
    }

    void display() const
    {
        std::cout << "Node ID: " << id
                  << " | Label: " << label << '\n';
    }
};


// ============================================================
// 7. PERFECT-FORWARDING OBJECT FACTORY
// ============================================================

template <typename T, typename... Args>
std::unique_ptr<T> make_graph_object(Args&&... args)
{
    return std::make_unique<T>(
        std::forward<Args>(args)...
    );
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    // --------------------------------------------------------
    // TEST 1: NAIVE FORWARDING
    // --------------------------------------------------------

    std::cout << "=== NAIVE FORWARDING ===\n";

    int number = 10;
    const int constant_number = 20;

    naive_wrapper(number);
    naive_wrapper(constant_number);
    naive_wrapper(30);


    // --------------------------------------------------------
    // TEST 2: PERFECT FORWARDING
    // --------------------------------------------------------

    std::cout << "\n=== PERFECT FORWARDING ===\n";

    perfect_wrapper(number);
    perfect_wrapper(constant_number);
    perfect_wrapper(40);
    perfect_wrapper(std::move(number));


    // --------------------------------------------------------
    // TEST 3: TEMPLATE ARGUMENT DEDUCTION
    // --------------------------------------------------------

    std::cout << "\n=== FORWARDING REFERENCE DEDUCTION ===\n";

    int value = 100;
    const int constant_value = 200;

    inspect_deduction(value);
    inspect_deduction(constant_value);
    inspect_deduction(300);


    // --------------------------------------------------------
    // TEST 4: GENERIC GRAPH OPERATION INVOCATION
    // --------------------------------------------------------

    std::cout << "\n=== GRAPH OPERATION INVOCATION ===\n";

    auto calculate_degree = [](int degree, int additional)
    {
        return degree + additional;
    };

    int degree_result = invoke_graph_operation(
        calculate_degree,
        7,
        2
    );

    std::cout << "Calculated degree: "
              << degree_result << '\n';


    auto calculate_edges = [](int vertices, int factor)
    {
        return vertices * factor;
    };

    int edge_result = invoke_graph_operation(
        calculate_edges,
        6,
        4
    );

    std::cout << "Calculated edge count: "
              << edge_result << '\n';


    // --------------------------------------------------------
    // TEST 5: PRESERVING REFERENCE RETURN TYPES
    // --------------------------------------------------------

    std::cout << "\n=== RETURN TYPE PRESERVATION ===\n";

    std::vector<int> degrees{2, 3, 3, 1};

    auto get_degree = [](std::vector<int>& values,
                         std::size_t index) -> int&
    {
        return values.at(index);
    };

    int& selected_degree = invoke_graph_operation(
        get_degree,
        degrees,
        1
    );

    selected_degree = 9;

    std::cout << "Updated degree list: ";

    for (int degree : degrees)
    {
        std::cout << degree << ' ';
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // TEST 6: PERFECT-FORWARDING OBJECT FACTORY
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE OBJECT FACTORY ===\n";

    auto node_a = make_graph_object<GraphNode>(
        5,
        std::string{"Vertex-A"}
    );

    std::string node_label = "Vertex-B";

    auto node_b = make_graph_object<GraphNode>(
        6,
        node_label
    );

    node_a->display();
    node_b->display();


    // --------------------------------------------------------
    // PROGRAM FINISHED
    // --------------------------------------------------------

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}