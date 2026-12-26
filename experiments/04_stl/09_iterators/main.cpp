#include <iostream>
#include <vector>
#include <array>
#include <list>
#include <forward_list>
#include <map>
#include <unordered_set>

#include <algorithm>
#include <iterator>
#include <type_traits>
#include <cstddef>

// ============================================================
// Utility: Print a Container
// ============================================================

template <typename Container>
void print_container(
    const Container& container,
    const char* label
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
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Basic Iterator Operations
    // --------------------------------------------------------

    std::cout << "=== Basic Iterator Operations ===\n";

    std::vector<int> numbers = {10, 20, 30, 40, 50};

    auto iterator = numbers.begin();

    std::cout << "First element: "
              << *iterator << '\n';

    ++iterator;

    std::cout << "After increment: "
              << *iterator << '\n';

    ++iterator;

    std::cout << "After another increment: "
              << *iterator << '\n';


    // --------------------------------------------------------
    // 2. Iterator Traversal
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Traversal ===\n";

    for (auto it = numbers.begin();
         it != numbers.end();
         ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 3. Random Access Iterator Operations
    // --------------------------------------------------------

    std::cout << "\n=== Random Access Iterator ===\n";

    auto random_iterator = numbers.begin();

    std::cout << "Element at offset 2: "
              << *(random_iterator + 2) << '\n';

    std::cout << "Element using index operator: "
              << random_iterator[3] << '\n';

    random_iterator += 2;

    std::cout << "After += 2: "
              << *random_iterator << '\n';

    random_iterator -= 1;

    std::cout << "After -= 1: "
              << *random_iterator << '\n';


    // --------------------------------------------------------
    // 4. Iterator Utilities
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Utilities ===\n";

    auto first = numbers.begin();

    auto last = numbers.end();

    std::cout << "Distance: "
              << std::distance(first, last) << '\n';

    auto fourth = std::next(first, 3);

    std::cout << "Third offset from begin: "
              << *fourth << '\n';

    auto previous = std::prev(last);

    std::cout << "Previous to end: "
              << *previous << '\n';

    auto advanced = numbers.begin();

    std::advance(advanced, 2);

    std::cout << "After advance by 2: "
              << *advanced << '\n';


    // --------------------------------------------------------
    // 5. Const Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Const Iterator ===\n";

    auto const_iterator = numbers.cbegin();

    std::cout << "First element: "
              << *const_iterator << '\n';

    std::cout << "Const iterator prevents modification "
              << "through this iterator.\n";


    // --------------------------------------------------------
    // 6. Reverse Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Reverse Iterator ===\n";

    for (auto it = numbers.rbegin();
         it != numbers.rend();
         ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 7. Bidirectional Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Bidirectional Iterator ===\n";

    std::list<int> linked_numbers = {10, 20, 30, 40};

    auto list_iterator = linked_numbers.begin();

    ++list_iterator;

    std::cout << "After forward movement: "
              << *list_iterator << '\n';

    ++list_iterator;

    std::cout << "After another forward movement: "
              << *list_iterator << '\n';

    --list_iterator;

    std::cout << "After backward movement: "
              << *list_iterator << '\n';


    // --------------------------------------------------------
    // 8. Forward Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Forward Iterator ===\n";

    std::forward_list<int> forward_numbers = {
        10, 20, 30, 40
    };

    auto forward_iterator = forward_numbers.begin();

    ++forward_iterator;

    std::cout << "After forward movement: "
              << *forward_iterator << '\n';

    // Forward iterators do not support --iterator.


    // --------------------------------------------------------
    // 9. Map Iterator and Arrow Operator
    // --------------------------------------------------------

    std::cout << "\n=== Map Iterator ===\n";

    std::map<int, std::string> students = {
        {1, "Alice"},
        {2, "Bob"},
        {3, "Charlie"}
    };

    for (auto it = students.begin();
         it != students.end();
         ++it)
    {
        std::cout << "ID: " << it->first
                  << ", Name: " << it->second << '\n';
    }


    // --------------------------------------------------------
    // 10. Unordered Set Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Unordered Set Iterator ===\n";

    std::unordered_set<int> vertices = {
        100, 200, 300, 400
    };

    for (auto it = vertices.begin();
         it != vertices.end();
         ++it)
    {
        std::cout << *it << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 11. STL Algorithm: find()
    // --------------------------------------------------------

    std::cout << "\n=== std::find() ===\n";

    auto found = std::find(
        numbers.begin(),
        numbers.end(),
        30
    );

    if (found != numbers.end())
    {
        std::cout << "Found element: "
                  << *found << '\n';
    }


    // --------------------------------------------------------
    // 12. STL Algorithm: count()
    // --------------------------------------------------------

    std::cout << "\n=== std::count() ===\n";

    std::vector<int> repeated_numbers = {
        10, 20, 30, 20, 40, 20, 50
    };

    auto occurrences = std::count(
        repeated_numbers.begin(),
        repeated_numbers.end(),
        20
    );

    std::cout << "Occurrences of 20: "
              << occurrences << '\n';


    // --------------------------------------------------------
    // 13. STL Algorithm: for_each()
    // --------------------------------------------------------

    std::cout << "\n=== std::for_each() ===\n";

    std::for_each(
        numbers.begin(),
        numbers.end(),
        [](int value)
        {
            std::cout << value * 2 << " ";
        }
    );

    std::cout << '\n';


    // --------------------------------------------------------
    // 14. STL Algorithm: sort()
    // --------------------------------------------------------

    std::cout << "\n=== std::sort() ===\n";

    std::vector<int> unsorted = {
        50, 10, 40, 20, 30
    };

    std::sort(
        unsorted.begin(),
        unsorted.end()
    );

    print_container(unsorted, "After sorting");


    // --------------------------------------------------------
    // 15. Container-Specific Sorting
    // --------------------------------------------------------

    std::cout << "\n=== std::list::sort() ===\n";

    std::list<int> unsorted_list = {
        50, 10, 40, 20, 30
    };

    unsorted_list.sort();

    print_container(unsorted_list, "Sorted list");


    // --------------------------------------------------------
    // 16. Iterator Category Verification
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Category Verification ===\n";

    using VectorIterator =
        std::vector<int>::iterator;

    using ListIterator =
        std::list<int>::iterator;

    using ForwardListIterator =
        std::forward_list<int>::iterator;

    using VectorCategory =
        typename std::iterator_traits<
            VectorIterator
        >::iterator_category;

    using ListCategory =
        typename std::iterator_traits<
            ListIterator
        >::iterator_category;

    using ForwardListCategory =
        typename std::iterator_traits<
            ForwardListIterator
        >::iterator_category;

    static_assert(
        std::is_base_of_v<
            std::random_access_iterator_tag,
            VectorCategory
        >
    );

    static_assert(
        std::is_base_of_v<
            std::bidirectional_iterator_tag,
            ListCategory
        >
    );

    static_assert(
        std::is_base_of_v<
            std::forward_iterator_tag,
            ForwardListCategory
        >
    );

    std::cout << "Vector: Random Access Iterator\n";
    std::cout << "List: Bidirectional Iterator\n";
    std::cout << "Forward List: Forward Iterator\n";


    // --------------------------------------------------------
    // 17. Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}