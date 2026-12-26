#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <iterator>
#include <cstdint>
#include <string>

// ============================================================
// Utility: Print a Container
// ============================================================

template <typename Container>
void print_container(
    const Container& container,
    const std::string& label
)
{
    std::cout << "\n=== " << label << " ===\n";

    for (const auto& element : container)
    {
        std::cout << element << " ";
    }

    std::cout << '\n';
}


// ============================================================
// Task Structure
// ============================================================

struct Task
{
    int priority;
    int id;
};


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. std::find()
    // --------------------------------------------------------

    std::cout << "=== std::find() ===\n";

    std::vector<int> numbers = {10, 20, 30, 40, 50};

    auto found = std::find(
        numbers.begin(),
        numbers.end(),
        30
    );

    if (found != numbers.end())
    {
        std::cout << "Found: " << *found << '\n';
    }
    else
    {
        std::cout << "Not found\n";
    }


    // --------------------------------------------------------
    // 2. std::find_if()
    // --------------------------------------------------------

    std::cout << "\n=== std::find_if() ===\n";

    auto found_if = std::find_if(
        numbers.begin(),
        numbers.end(),
        [](int value)
        {
            return value > 30;
        }
    );

    if (found_if != numbers.end())
    {
        std::cout << "First value greater than 30: "
                  << *found_if << '\n';
    }


    // --------------------------------------------------------
    // 3. std::binary_search()
    // --------------------------------------------------------

    std::cout << "\n=== std::binary_search() ===\n";

    bool exists = std::binary_search(
        numbers.begin(),
        numbers.end(),
        40
    );

    std::cout << "40 exists: "
              << std::boolalpha << exists << '\n';


    // --------------------------------------------------------
    // 4. std::count() and std::count_if()
    // --------------------------------------------------------

    std::cout << "\n=== Counting Algorithms ===\n";

    std::vector<int> repeated = {
        10, 20, 20, 30, 20, 40, 50
    };

    auto occurrences = std::count(
        repeated.begin(),
        repeated.end(),
        20
    );

    std::cout << "Occurrences of 20: "
              << occurrences << '\n';

    auto greater_than_25 = std::count_if(
        repeated.begin(),
        repeated.end(),
        [](int value)
        {
            return value > 25;
        }
    );

    std::cout << "Values greater than 25: "
              << greater_than_25 << '\n';


    // --------------------------------------------------------
    // 5. std::sort()
    // --------------------------------------------------------

    std::cout << "\n=== std::sort() ===\n";

    std::vector<int> unsorted = {
        50, 10, 40, 20, 30
    };

    std::sort(
        unsorted.begin(),
        unsorted.end()
    );

    print_container(unsorted, "Ascending order");


    // --------------------------------------------------------
    // 6. Custom Sorting
    // --------------------------------------------------------

    std::cout << "\n=== Custom Sorting ===\n";

    std::sort(
        unsorted.begin(),
        unsorted.end(),
        [](int a, int b)
        {
            return a > b;
        }
    );

    print_container(unsorted, "Descending order");


    // --------------------------------------------------------
    // 7. std::stable_sort()
    // --------------------------------------------------------

    std::cout << "\n=== std::stable_sort() ===\n";

    std::vector<Task> tasks = {
        {2, 101},
        {1, 102},
        {2, 103},
        {1, 104},
        {3, 105}
    };

    std::stable_sort(
        tasks.begin(),
        tasks.end(),
        [](const Task& a, const Task& b)
        {
            return a.priority < b.priority;
        }
    );

    for (const Task& task : tasks)
    {
        std::cout << "Priority: " << task.priority
                  << ", Task ID: " << task.id << '\n';
    }


    // --------------------------------------------------------
    // 8. std::partial_sort()
    // --------------------------------------------------------

    std::cout << "\n=== std::partial_sort() ===\n";

    std::vector<int> partial = {
        9, 1, 8, 2, 7, 3, 6, 4, 5
    };

    std::partial_sort(
        partial.begin(),
        partial.begin() + 3,
        partial.end()
    );

    std::cout << "First three elements: ";

    for (auto it = partial.begin();
         it != partial.begin() + 3;
         ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 9. lower_bound(), upper_bound(), equal_range()
    // --------------------------------------------------------

    std::cout << "\n=== Sorted Range Search ===\n";

    std::vector<int> sorted = {
        10, 20, 20, 20, 30, 40
    };

    auto lower = std::lower_bound(
        sorted.begin(),
        sorted.end(),
        20
    );

    auto upper = std::upper_bound(
        sorted.begin(),
        sorted.end(),
        20
    );

    auto [range_first, range_last] = std::equal_range(
        sorted.begin(),
        sorted.end(),
        20
    );

    std::cout << "lower_bound: " << *lower << '\n';
    std::cout << "upper_bound: " << *upper << '\n';

    std::cout << "Number of occurrences using equal_range: "
              << std::distance(range_first, range_last) << '\n';


    // --------------------------------------------------------
    // 10. std::transform()
    // --------------------------------------------------------

    std::cout << "\n=== std::transform() ===\n";

    std::vector<int> original = {
        1, 2, 3, 4, 5
    };

    std::vector<int> squares;

    std::transform(
        original.begin(),
        original.end(),
        std::back_inserter(squares),
        [](int value)
        {
            return value * value;
        }
    );

    print_container(original, "Original values");

    print_container(squares, "Squared values");


    // --------------------------------------------------------
    // 11. std::replace()
    // --------------------------------------------------------

    std::cout << "\n=== std::replace() ===\n";

    std::vector<int> replace_values = {
        10, 20, 30, 20, 40
    };

    std::replace(
        replace_values.begin(),
        replace_values.end(),
        20,
        99
    );

    print_container(replace_values, "After replacement");


    // --------------------------------------------------------
    // 12. std::replace_if()
    // --------------------------------------------------------

    std::cout << "\n=== std::replace_if() ===\n";

    std::replace_if(
        replace_values.begin(),
        replace_values.end(),
        [](int value)
        {
            return value > 30;
        },
        0
    );

    print_container(replace_values, "After conditional replacement");


    // --------------------------------------------------------
    // 13. Erase-Remove Idiom
    // --------------------------------------------------------

    std::cout << "\n=== Erase-Remove Idiom ===\n";

    std::vector<int> remove_values = {
        10, 15, 20, 25, 30, 35
    };

    auto new_end = std::remove_if(
        remove_values.begin(),
        remove_values.end(),
        [](int value)
        {
            return value % 2 == 0;
        }
    );

    std::cout << "Logical size after remove_if: "
              << std::distance(remove_values.begin(), new_end)
              << '\n';

    remove_values.erase(
        new_end,
        remove_values.end()
    );

    print_container(remove_values, "After erase-remove");


    // --------------------------------------------------------
    // 14. C++20 std::erase_if()
    // --------------------------------------------------------

    std::cout << "\n=== C++20 std::erase_if() ===\n";

    std::vector<int> erase_values = {
        10, 15, 20, 25, 30, 35
    };

    const auto erased_count = std::erase_if(
        erase_values,
        [](int value)
        {
            return value % 2 == 0;
        }
    );

    std::cout << "Elements erased: "
              << erased_count << '\n';

    print_container(erase_values, "After std::erase_if()");


    // --------------------------------------------------------
    // 15. std::accumulate()
    // --------------------------------------------------------

    std::cout << "\n=== std::accumulate() ===\n";

    std::vector<int> values = {
        10, 20, 30, 40, 50
    };

    std::int64_t total = std::accumulate(
        values.begin(),
        values.end(),
        std::int64_t{0}
    );

    std::cout << "Sum: " << total << '\n';


    // --------------------------------------------------------
    // 16. std::iota()
    // --------------------------------------------------------

    std::cout << "\n=== std::iota() ===\n";

    std::vector<int> generated(10);

    std::iota(
        generated.begin(),
        generated.end(),
        100
    );

    print_container(generated, "Generated sequence");


    // --------------------------------------------------------
    // 17. Min/Max Algorithms
    // --------------------------------------------------------

    std::cout << "\n=== Min/Max Algorithms ===\n";

    std::vector<int> measurements = {
        45, 12, 78, 23, 90, 34
    };

    auto minimum = std::min_element(
        measurements.begin(),
        measurements.end()
    );

    auto maximum = std::max_element(
        measurements.begin(),
        measurements.end()
    );

    auto [min_it, max_it] = std::minmax_element(
        measurements.begin(),
        measurements.end()
    );

    std::cout << "Minimum: " << *minimum << '\n';
    std::cout << "Maximum: " << *maximum << '\n';

    std::cout << "Minmax minimum: " << *min_it << '\n';
    std::cout << "Minmax maximum: " << *max_it << '\n';


    // --------------------------------------------------------
    // 18. Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}