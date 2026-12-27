#include <algorithm>
#include <iostream>
#include <vector>

// Global variable.
// It does not need to be captured by a lambda.
int global_adjustment = 5;

int main()
{
    std::vector<int> degrees{1, 4, 2, 7, 3, 5, 0, 6};

    // =========================================================
    // EXPERIMENT 1: DEFAULT CAPTURE BY VALUE [=]
    // =========================================================

    std::cout << "\n=== DEFAULT CAPTURE BY VALUE ===\n";

    int threshold = 4;
    int multiplier = 2;

    auto value_lambda = [=]()
    {
        return threshold * multiplier;
    };

    threshold = 10;
    multiplier = 5;

    std::cout << "Original threshold: "
              << threshold << '\n';

    std::cout << "Original multiplier: "
              << multiplier << '\n';

    std::cout << "Lambda result: "
              << value_lambda() << '\n';


    // =========================================================
    // EXPERIMENT 2: DEFAULT CAPTURE BY REFERENCE [&]
    // =========================================================

    std::cout << "\n=== DEFAULT CAPTURE BY REFERENCE ===\n";

    int live_threshold = 4;
    int live_multiplier = 2;

    auto reference_lambda = [&]()
    {
        return live_threshold * live_multiplier;
    };

    live_threshold = 10;
    live_multiplier = 5;

    std::cout << "Original threshold: "
              << live_threshold << '\n';

    std::cout << "Original multiplier: "
              << live_multiplier << '\n';

    std::cout << "Lambda result: "
              << reference_lambda() << '\n';


    // =========================================================
    // EXPERIMENT 3: ONLY REQUIRED VARIABLES ARE CAPTURED
    // =========================================================

    std::cout << "\n=== ONLY REQUIRED VARIABLES ===\n";

    int required_value = 20;
    int unused_value = 999;

    auto use_required_value = [=]()
    {
        return required_value * 2;
    };

    std::cout << "Lambda result: "
              << use_required_value() << '\n';

    std::cout << "Unused original variable: "
              << unused_value << '\n';


    // =========================================================
    // EXPERIMENT 4: MIXED CAPTURE [=, &variable]
    // =========================================================

    std::cout << "\n=== MIXED CAPTURE: [=, &variable] ===\n";

    int live_minimum = 4;
    int fixed_upper_bound = 8;

    auto mixed_value_reference = [=, &live_minimum](int degree)
    {
        return degree >= live_minimum &&
               degree < fixed_upper_bound;
    };

    live_minimum = 5;
    fixed_upper_bound = 100;

    int mixed_count = std::count_if(
        degrees.begin(),
        degrees.end(),
        mixed_value_reference
    );

    std::cout << "Live minimum: "
              << live_minimum << '\n';

    std::cout << "Original upper bound: "
              << fixed_upper_bound << '\n';

    std::cout << "Qualifying nodes: "
              << mixed_count << '\n';


    // =========================================================
    // EXPERIMENT 5: MIXED CAPTURE [&, variable]
    // =========================================================

    std::cout << "\n=== MIXED CAPTURE: [&, variable] ===\n";

    int dynamic_cutoff = 2;
    int fixed_margin = 1;

    auto mixed_reference_value = [&, fixed_margin](int degree)
    {
        return degree >= dynamic_cutoff + fixed_margin;
    };

    dynamic_cutoff = 4;
    fixed_margin = 100;

    int mixed_reference_count = std::count_if(
        degrees.begin(),
        degrees.end(),
        mixed_reference_value
    );

    std::cout << "Dynamic cutoff: "
              << dynamic_cutoff << '\n';

    std::cout << "Original fixed margin: "
              << fixed_margin << '\n';

    std::cout << "Qualifying nodes: "
              << mixed_reference_count << '\n';


    // =========================================================
    // EXPERIMENT 6: ACCESS GLOBAL WITHOUT CAPTURE
    // =========================================================

    std::cout << "\n=== GLOBAL VARIABLE WITHOUT CAPTURE ===\n";

    auto add_global_adjustment = [](int value)
    {
        return value + global_adjustment;
    };

    std::cout << "Result: "
              << add_global_adjustment(10) << '\n';


    // =========================================================
    // EXPERIMENT 7: GRAPHFORGE APPLICATION
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: NODE DEGREE ANALYSIS ===\n";

    int minimum_degree = 3;
    int processed_nodes = 0;

    auto process_node = [=, &processed_nodes](int degree)
    {
        ++processed_nodes;

        return degree >= minimum_degree;
    };

    int qualifying_nodes = std::count_if(
        degrees.begin(),
        degrees.end(),
        process_node
    );

    std::cout << "Minimum degree: "
              << minimum_degree << '\n';

    std::cout << "Qualifying nodes: "
              << qualifying_nodes << '\n';

    std::cout << "Processed nodes: "
              << processed_nodes << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}