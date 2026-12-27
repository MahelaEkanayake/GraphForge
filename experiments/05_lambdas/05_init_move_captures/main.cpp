#include <iostream>
#include <vector>
#include <memory>
#include <numeric>
#include <algorithm>
#include <type_traits>
#include <utility>

int main()
{
    // =========================================================
    // EXPERIMENT 1: INIT CAPTURE WITH A NEW VARIABLE NAME
    // =========================================================

    std::cout << "\n=== INIT CAPTURE WITH RENAMED VARIABLE ===\n";

    int threshold = 10;

    auto checker = [captured_threshold = threshold](int value)
    {
        return value >= captured_threshold;
    };

    threshold = 100;

    std::cout << "Original threshold: "
              << threshold << '\n';

    std::cout << std::boolalpha;

    std::cout << "Captured threshold result for 50: "
              << checker(50) << '\n';


    // =========================================================
    // EXPERIMENT 2: INIT CAPTURE WITH AN EXPRESSION
    // =========================================================

    std::cout << "\n=== INIT CAPTURE WITH EXPRESSION ===\n";

    int base = 5;
    int multiplier = 3;

    auto calculate = [scale = base * multiplier](int value)
    {
        return value * scale;
    };

    base = 100;
    multiplier = 100;

    std::cout << "Original base: "
              << base << '\n';

    std::cout << "Original multiplier: "
              << multiplier << '\n';

    std::cout << "Calculated result: "
              << calculate(4) << '\n';


    // =========================================================
    // EXPERIMENT 3: COPY INIT CAPTURE WITH A VECTOR
    // =========================================================

    std::cout << "\n=== COPY INIT CAPTURE: VECTOR ===\n";

    std::vector<int> source{10, 20, 30, 40, 50};

    auto calculate_sum = [data = source]()
    {
        return std::accumulate(
            data.begin(),
            data.end(),
            0
        );
    };

    source.clear();

    std::cout << "Original vector size after clear: "
              << source.size() << '\n';

    std::cout << "Captured vector sum: "
              << calculate_sum() << '\n';


    // =========================================================
    // EXPERIMENT 4: MOVE CAPTURE WITH UNIQUE_PTR
    // =========================================================

    std::cout << "\n=== MOVE CAPTURE: UNIQUE_PTR ===\n";

    auto original = std::make_unique<int>(42);

    auto reader = [owned = std::move(original)]()
    {
        return *owned;
    };

    std::cout << "Original pointer is null: "
              << (original == nullptr) << '\n';

    std::cout << "Captured pointer value: "
              << reader() << '\n';


    // =========================================================
    // EXPERIMENT 5: MOVE CAPTURE WITH A VECTOR
    // =========================================================

    std::cout << "\n=== MOVE CAPTURE: GRAPH NEIGHBOURS ===\n";

    std::vector<int> neighbours{2, 4, 7, 9};

    auto analyse = [data = std::move(neighbours)]()
    {
        const int sum = std::accumulate(
            data.begin(),
            data.end(),
            0
        );

        return std::pair<std::size_t, int>{
            data.size(),
            sum
        };
    };

    const auto result = analyse();

    std::cout << "Number of neighbours: "
              << result.first << '\n';

    std::cout << "Neighbour degree sum: "
              << result.second << '\n';


    // =========================================================
    // EXPERIMENT 6: REFERENCE INIT CAPTURE
    // =========================================================

    std::cout << "\n=== REFERENCE INIT CAPTURE ===\n";

    int counter = 0;

    auto increment = [&live_counter = counter]()
    {
        ++live_counter;
    };

    increment();
    increment();
    increment();

    std::cout << "Counter: "
              << counter << '\n';


    // =========================================================
    // EXPERIMENT 7: MOVE-ONLY CLOSURE OBJECT
    // =========================================================

    std::cout << "\n=== MOVE-ONLY CLOSURE ===\n";

    auto task = [resource = std::make_unique<int>(7)]()
    {
        return *resource;
    };

    static_assert(
        !std::is_copy_constructible_v<decltype(task)>
    );

    static_assert(
        std::is_move_constructible_v<decltype(task)>
    );

    auto moved_task = std::move(task);

    std::cout << "Copy constructible: "
              << std::is_copy_constructible_v<decltype(moved_task)>
              << '\n';

    std::cout << "Move constructible: "
              << std::is_move_constructible_v<decltype(moved_task)>
              << '\n';

    std::cout << "Moved task result: "
              << moved_task() << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}