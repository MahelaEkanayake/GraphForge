#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// Demonstrates safe value capture when returning a lambda.
auto create_safe_reader()
{
    int local_value = 42;

    return [local_value]()
    {
        return local_value;
    };
}

int main()
{
    // =========================================================
    // EXPERIMENT 1: CAPTURE BY VALUE
    // =========================================================

    std::cout << "\n=== CAPTURE BY VALUE ===\n";

    int score = 10;

    auto value_capture = [score]()
    {
        return score;
    };

    std::cout << "Original score before change: "
              << score << '\n';

    score = 50;

    std::cout << "Original score after change: "
              << score << '\n';

    std::cout << "Lambda captured score: "
              << value_capture() << '\n';


    // =========================================================
    // EXPERIMENT 2: CAPTURE BY REFERENCE
    // =========================================================

    std::cout << "\n=== CAPTURE BY REFERENCE ===\n";

    int reference_score = 10;

    auto reference_capture = [&reference_score]()
    {
        return reference_score;
    };

    std::cout << "Original score before change: "
              << reference_score << '\n';

    reference_score = 50;

    std::cout << "Original score after change: "
              << reference_score << '\n';

    std::cout << "Lambda sees score: "
              << reference_capture() << '\n';


    // =========================================================
    // EXPERIMENT 3: MODIFY ORIGINAL VARIABLE
    // =========================================================

    std::cout << "\n=== MODIFY ORIGINAL VARIABLE ===\n";

    int counter = 0;

    auto increment = [&counter]()
    {
        ++counter;
    };

    increment();
    increment();
    increment();

    std::cout << "Counter after three increments: "
              << counter << '\n';


    // =========================================================
    // EXPERIMENT 4: COPYING A VALUE-CAPTURING CLOSURE
    // =========================================================

    std::cout << "\n=== COPYING A CLOSURE OBJECT ===\n";

    int threshold = 25;

    auto is_large = [threshold](int number)
    {
        return number > threshold;
    };

    auto copied_predicate = is_large;

    threshold = 100;

    std::cout << "Original lambda: "
              << std::boolalpha
              << is_large(50) << '\n';

    std::cout << "Copied lambda: "
              << copied_predicate(50) << '\n';

    std::cout << "Original threshold: "
              << threshold << '\n';


    // =========================================================
    // EXPERIMENT 5: GRAPHFORGE-STYLE VALUE CAPTURE
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: VALUE CAPTURE ===\n";

    std::vector<int> degrees{1, 4, 2, 7, 3, 5, 0, 6};

    int minimum_degree = 4;

    auto qualifies = [minimum_degree](int degree)
    {
        return degree >= minimum_degree;
    };

    std::cout << "Minimum degree at creation: "
              << minimum_degree << '\n';

    minimum_degree = 6;

    int qualifying_nodes = std::count_if(
        degrees.begin(),
        degrees.end(),
        qualifies
    );

    std::cout << "Minimum degree after change: "
              << minimum_degree << '\n';

    std::cout << "Qualifying nodes: "
              << qualifying_nodes << '\n';


    // =========================================================
    // EXPERIMENT 6: GRAPHFORGE-STYLE REFERENCE CAPTURE
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: REFERENCE CAPTURE ===\n";

    int live_minimum_degree = 4;

    auto live_qualifies = [&live_minimum_degree](int degree)
    {
        return degree >= live_minimum_degree;
    };

    int initial_count = std::count_if(
        degrees.begin(),
        degrees.end(),
        live_qualifies
    );

    std::cout << "Qualifying nodes with threshold 4: "
              << initial_count << '\n';

    live_minimum_degree = 6;

    int updated_count = std::count_if(
        degrees.begin(),
        degrees.end(),
        live_qualifies
    );

    std::cout << "Qualifying nodes with threshold 6: "
              << updated_count << '\n';


    // =========================================================
    // EXPERIMENT 7: NO CAPTURE
    // =========================================================

    std::cout << "\n=== LAMBDA WITHOUT CAPTURE ===\n";

    auto get_default_capacity = []()
    {
        return 1024;
    };

    std::cout << "Default capacity: "
              << get_default_capacity() << '\n';


    // =========================================================
    // EXPERIMENT 8: SAFE VALUE CAPTURE AND LIFETIME
    // =========================================================

    std::cout << "\n=== SAFE VALUE CAPTURE ===\n";

    auto safe_reader = create_safe_reader();

    std::cout << "Returned lambda value: "
              << safe_reader() << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}