#include <functional>
#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
#include <memory>

// =============================================================
// GRAPH NODE
// =============================================================

struct Node
{
    int id;
    int degree;
    double weight;
};

// =============================================================
// FUNCTION OBJECT
// =============================================================

class DegreeChecker
{
private:
    int minimum_degree;

public:
    explicit DegreeChecker(int minimum)
        : minimum_degree(minimum)
    {
    }

    bool operator()(const Node& node) const
    {
        return node.degree >= minimum_degree;
    }
};

// =============================================================
// ORDINARY FUNCTION
// =============================================================

int calculate_sum(int a, int b)
{
    return a + b;
}

int main()
{
    // =========================================================
    // EXPERIMENT 1: FUNCTION OBJECT
    // =========================================================

    std::cout << "\n=== FUNCTION OBJECT ===\n";

    DegreeChecker checker(3);

    Node node{1, 5, 1.2};

    std::cout << std::boolalpha;

    std::cout << "Node qualifies: "
              << checker(node) << '\n';


    // =========================================================
    // EXPERIMENT 2: DIFFERENT CALLABLE TYPES
    // =========================================================

    std::cout << "\n=== DIFFERENT CALLABLE TYPES ===\n";

    std::function<int(int, int)> operation;

    operation = calculate_sum;

    std::cout << "Ordinary function: "
              << operation(10, 20) << '\n';

    operation = [](int a, int b)
    {
        return a * b;
    };

    std::cout << "Lambda: "
              << operation(10, 20) << '\n';

    operation = [](int a, int b)
    {
        return a - b;
    };

    std::cout << "Another lambda: "
              << operation(10, 20) << '\n';


    // =========================================================
    // EXPERIMENT 3: HETEROGENEOUS LAMBDA COLLECTION
    // =========================================================

    std::cout << "\n=== HETEROGENEOUS LAMBDA COLLECTION ===\n";

    std::vector<std::function<int(int)>> operations;

    operations.emplace_back([](int value)
    {
        return value + 10;
    });

    operations.emplace_back([](int value)
    {
        return value * 2;
    });

    operations.emplace_back([](int value)
    {
        return value * value;
    });

    for (const auto& operation_in_list : operations)
    {
        std::cout << operation_in_list(5) << '\n';
    }


    // =========================================================
    // EXPERIMENT 4: STATEFUL LAMBDA IN STD::FUNCTION
    // =========================================================

    std::cout << "\n=== STATEFUL LAMBDA IN STD::FUNCTION ===\n";

    std::function<int()> counter =
        [value = 0]() mutable
        {
            return ++value;
        };

    std::cout << "First call: "
              << counter() << '\n';

    std::cout << "Second call: "
              << counter() << '\n';

    std::cout << "Third call: "
              << counter() << '\n';


    // =========================================================
    // EXPERIMENT 5: COPYING STD::FUNCTION
    // =========================================================

    std::cout << "\n=== COPYING STD::FUNCTION ===\n";

    auto copied_counter = counter;

    std::cout << "Original counter: "
              << counter() << '\n';

    std::cout << "Copied counter: "
              << copied_counter() << '\n';

    std::cout << "Original counter again: "
              << counter() << '\n';

    std::cout << "Copied counter again: "
              << copied_counter() << '\n';


    // =========================================================
    // EXPERIMENT 6: EMPTY STD::FUNCTION
    // =========================================================

    std::cout << "\n=== EMPTY STD::FUNCTION ===\n";

    std::function<void()> empty_callback;

    if (empty_callback)
    {
        std::cout << "Callback is available.\n";
    }
    else
    {
        std::cout << "Callback is empty.\n";
    }

    try
    {
        empty_callback();
    }
    catch (const std::bad_function_call&)
    {
        std::cout << "Caught bad_function_call.\n";
    }


    // =========================================================
    // EXPERIMENT 7: MOVE-ONLY CALLABLE TRAIT
    // =========================================================

    std::cout << "\n=== MOVE-ONLY CALLABLE ===\n";

    auto move_only_task = [resource = std::make_unique<int>(42)]()
    {
        return *resource;
    };

    static_assert(
        !std::is_copy_constructible_v<decltype(move_only_task)>
    );

    static_assert(
        std::is_move_constructible_v<decltype(move_only_task)>
    );

    std::cout << "Callable is copy constructible: "
              << std::is_copy_constructible_v<decltype(move_only_task)>
              << '\n';

    std::cout << "Callable is move constructible: "
              << std::is_move_constructible_v<decltype(move_only_task)>
              << '\n';

    std::cout << "Move-only task result: "
              << move_only_task() << '\n';


    // =========================================================
    // EXPERIMENT 8: GRAPHFORGE CALLBACK REGISTRY
    // =========================================================

    std::cout << "\n=== GRAPHFORGE CALLBACK REGISTRY ===\n";

    std::vector<Node> nodes{
        {1, 2, 0.5},
        {2, 5, 1.2},
        {3, 1, 0.8},
        {4, 7, 2.0},
        {5, 3, 1.5},
        {6, 4, 0.9}
    };

    const int minimum_degree = 3;

    double total_weighted_degree = 0.0;

    using NodeCallback = std::function<void(const Node&)>;

    std::vector<NodeCallback> callbacks;

    // Callback 1: Display node information.

    callbacks.emplace_back([](const Node& node)
    {
        std::cout << "Processing node "
                  << node.id
                  << " | Degree: "
                  << node.degree << '\n';
    });

    // Callback 2: Check node degree.

    callbacks.emplace_back([minimum_degree](const Node& node)
    {
        if (node.degree >= minimum_degree)
        {
            std::cout << "  High-degree node detected.\n";
        }
    });

    // Callback 3: Update weighted degree.

    callbacks.emplace_back(
        [&total_weighted_degree](const Node& node)
        {
            total_weighted_degree +=
                node.degree * node.weight;
        }
    );

    // Execute every registered callback for every node.

    for (const Node& current_node : nodes)
    {
        for (const auto& callback : callbacks)
        {
            callback(current_node);
        }
    }

    std::cout << "Total weighted degree: "
              << total_weighted_degree << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}