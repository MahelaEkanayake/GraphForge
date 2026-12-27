#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <type_traits>

// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Lambda Without Parameters
    // --------------------------------------------------------

    std::cout << "=== LAMBDA WITHOUT PARAMETERS ===\n";

    auto greet = []
    {
        std::cout << "Welcome to GraphForge!\n";
    };

    greet();


    // --------------------------------------------------------
    // 2. Lambda With Parameters
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH PARAMETERS ===\n";

    auto add = [](int a, int b)
    {
        return a + b;
    };

    auto multiply = [](int a, int b)
    {
        return a * b;
    };

    std::cout << "Addition: "
              << add(10, 20) << '\n';

    std::cout << "Multiplication: "
              << multiply(10, 20) << '\n';


    // --------------------------------------------------------
    // 3. Automatic Return Type Deduction
    // --------------------------------------------------------

    std::cout << "\n=== RETURN TYPE DEDUCTION ===\n";

    auto calculate_average = [](double a, double b)
    {
        return (a + b) / 2.0;
    };

    std::cout << "Average: "
              << calculate_average(10.0, 20.0)
              << '\n';


    // --------------------------------------------------------
    // 4. Explicit Return Type
    // --------------------------------------------------------

    std::cout << "\n=== EXPLICIT RETURN TYPE ===\n";

    auto calculate_ratio = [](int numerator, int denominator)
        -> double
    {
        if (denominator == 0)
        {
            return 0.0;
        }

        return static_cast<double>(numerator) / denominator;
    };

    std::cout << "Ratio: "
              << calculate_ratio(10, 4) << '\n';


    // --------------------------------------------------------
    // 5. Lambda As Callable Object
    // --------------------------------------------------------

    std::cout << "\n=== CLOSURE OBJECT ===\n";

    auto increment = [](int value)
    {
        return value + 1;
    };

    std::cout << "Result: "
              << increment(100) << '\n';

    std::cout << "Lambda has a callable operator(): "
              << increment.operator()(100) << '\n';


    // --------------------------------------------------------
    // 6. Different Lambda Expressions Have Different Types
    // --------------------------------------------------------

    std::cout << "\n=== CLOSURE TYPES ===\n";

    auto first = [](int value)
    {
        return value + 1;
    };

    auto second = [](int value)
    {
        return value + 1;
    };

    static_assert(
        !std::is_same_v<
            decltype(first),
            decltype(second)
        >
    );

    std::cout << "First lambda result: "
              << first(10) << '\n';

    std::cout << "Second lambda result: "
              << second(10) << '\n';

    std::cout << "The two lambda expressions have different types.\n";


    // --------------------------------------------------------
    // 7. std::for_each()
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH std::for_each ===\n";

    std::vector<int> numbers = {
        10, 20, 30, 40, 50
    };

    std::for_each(
        numbers.begin(),
        numbers.end(),
        [](int value)
        {
            std::cout << value << " ";
        }
    );

    std::cout << '\n';


    // --------------------------------------------------------
    // 8. std::sort()
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH std::sort ===\n";

    std::vector<int> unsorted = {
        50, 10, 40, 20, 30
    };

    std::sort(
        unsorted.begin(),
        unsorted.end(),
        [](int a, int b)
        {
            return a > b;
        }
    );

    std::cout << "Descending order: ";

    for (const auto value : unsorted)
    {
        std::cout << value << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 9. std::count_if()
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH std::count_if ===\n";

    auto even_count = std::count_if(
        numbers.begin(),
        numbers.end(),
        [](int value)
        {
            return value % 2 == 0;
        }
    );

    std::cout << "Even number count: "
              << even_count << '\n';


    // --------------------------------------------------------
    // 10. std::find_if()
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH std::find_if ===\n";

    auto found = std::find_if(
        numbers.begin(),
        numbers.end(),
        [](int value)
        {
            return value > 25;
        }
    );

    if (found != numbers.end())
    {
        std::cout << "First value greater than 25: "
                  << *found << '\n';
    }


    // --------------------------------------------------------
    // 11. Lambda With Numeric Algorithms
    // --------------------------------------------------------

    std::cout << "\n=== LAMBDA WITH std::accumulate ===\n";

    int product = std::accumulate(
        numbers.begin(),
        numbers.end(),
        1,
        [](int accumulated, int value)
        {
            return accumulated * value;
        }
    );

    std::cout << "Product of elements: "
              << product << '\n';


    // --------------------------------------------------------
    // 12. Finished
    // --------------------------------------------------------

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}