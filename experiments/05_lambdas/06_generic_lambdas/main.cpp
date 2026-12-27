#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// =============================================================
// GRAPH DATA STRUCTURES
// =============================================================

struct Node
{
    int id;
    int degree;
};

struct WeightedNode
{
    int id;
    int degree;
    double weight;
};

int main()
{
    // =========================================================
    // EXPERIMENT 1: GENERIC LAMBDA WITH DIFFERENT TYPES
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: DIFFERENT TYPES ===\n";

    auto display = [](const auto& value)
    {
        std::cout << value << '\n';
    };

    display(42);
    display(3.14);
    display(std::string("GraphForge"));


    // =========================================================
    // EXPERIMENT 2: GENERIC ADDITION
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: ADDITION ===\n";

    auto add = [](auto left, auto right)
    {
        return left + right;
    };

    std::cout << "Integer addition: "
              << add(10, 20) << '\n';

    std::cout << "Double addition: "
              << add(1.5, 2.25) << '\n';

    std::cout << "Mixed addition: "
              << add(10, 2.5) << '\n';


    // =========================================================
    // EXPERIMENT 3: GENERIC PREDICATE
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: PREDICATE ===\n";

    std::vector<int> integers{-3, 0, 4, 8};

    std::vector<double> measurements{-1.5, 0.0, 2.5, 7.5};

    auto is_positive = [](const auto& value)
    {
        return value > 0;
    };

    const auto positive_integers = std::count_if(
        integers.begin(),
        integers.end(),
        is_positive
    );

    const auto positive_measurements = std::count_if(
        measurements.begin(),
        measurements.end(),
        is_positive
    );

    std::cout << "Positive integers: "
              << positive_integers << '\n';

    std::cout << "Positive measurements: "
              << positive_measurements << '\n';


    // =========================================================
    // EXPERIMENT 4: GENERIC LAMBDA WITH TRANSFORM
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: TRANSFORM ===\n";

    std::vector<int> raw_values{1, 2, 3, 4};

    std::vector<double> transformed_values;

    auto scale = [](const auto& value)
    {
        return value * 1.5;
    };

    std::transform(
        raw_values.begin(),
        raw_values.end(),
        std::back_inserter(transformed_values),
        scale
    );

    std::cout << "Transformed values: ";

    for (const auto& value : transformed_values)
    {
        std::cout << value << ' ';
    }

    std::cout << '\n';


    // =========================================================
    // EXPERIMENT 5: GENERIC COMPARATOR
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: SORTING ===\n";

    std::vector<Node> nodes{
        {1, 5},
        {2, 2},
        {3, 8}
    };

    std::sort(
        nodes.begin(),
        nodes.end(),
        [](const auto& left, const auto& right)
        {
            return left.degree < right.degree;
        }
    );

    for (const auto& node : nodes)
    {
        std::cout << "Node "
                  << node.id
                  << ": degree "
                  << node.degree << '\n';
    }


    // =========================================================
    // EXPERIMENT 6: GENERIC LAMBDA WITH CAPTURE
    // =========================================================

    std::cout << "\n=== GENERIC LAMBDA: CAPTURE ===\n";

    int minimum_degree = 3;

    auto qualifies = [minimum_degree](const auto& node)
    {
        return node.degree >= minimum_degree;
    };

    std::vector<Node> basic_nodes{
        {1, 2},
        {2, 4},
        {3, 6},
        {4, 1}
    };

    std::vector<WeightedNode> weighted_nodes{
        {10, 3, 0.8},
        {11, 1, 0.4},
        {12, 5, 0.9}
    };

    const auto basic_count = std::count_if(
        basic_nodes.begin(),
        basic_nodes.end(),
        qualifies
    );

    const auto weighted_count = std::count_if(
        weighted_nodes.begin(),
        weighted_nodes.end(),
        qualifies
    );

    std::cout << "Minimum degree: "
              << minimum_degree << '\n';

    std::cout << "Qualifying basic nodes: "
              << basic_count << '\n';

    std::cout << "Qualifying weighted nodes: "
              << weighted_count << '\n';


    // =========================================================
    // EXPERIMENT 7: REUSING A GENERIC NODE DISPLAY LAMBDA
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: GENERIC NODE DISPLAY ===\n";

    auto display_node = [](const auto& node)
    {
        std::cout << "Node ID: "
                  << node.id
                  << " | Degree: "
                  << node.degree << '\n';
    };

    std::cout << "\nBasic nodes:\n";

    std::for_each(
        basic_nodes.begin(),
        basic_nodes.end(),
        display_node
    );

    std::cout << "\nWeighted nodes:\n";

    std::for_each(
        weighted_nodes.begin(),
        weighted_nodes.end(),
        display_node
    );


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}