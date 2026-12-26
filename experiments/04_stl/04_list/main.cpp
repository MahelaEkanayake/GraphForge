#include <iostream>
#include <list>
#include <cstdint>
#include <cstddef>
#include <iterator>

// ============================================================
// Utility: Print List
// ============================================================

void print_list(
    const std::list<std::uint32_t>& vertices,
    const char* label
)
{
    std::cout << "\n=== " << label << " ===\n";

    std::cout << "Size: " << vertices.size() << '\n';

    std::cout << "Elements: ";

    if (vertices.empty())
    {
        std::cout << "<empty>";
    }

    for (std::uint32_t vertex : vertices)
    {
        std::cout << vertex << " ";
    }

    std::cout << '\n';
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Create Empty List
    // --------------------------------------------------------

    std::cout << "=== Create Empty List ===\n";

    std::list<std::uint32_t> vertices;

    print_list(vertices, "Initial List");


    // --------------------------------------------------------
    // 2. Insert at Back
    // --------------------------------------------------------

    std::cout << "\n=== push_back() ===\n";

    vertices.push_back(100);
    vertices.push_back(200);
    vertices.push_back(300);

    print_list(vertices, "After push_back");


    // --------------------------------------------------------
    // 3. Insert at Front
    // --------------------------------------------------------

    std::cout << "\n=== push_front() ===\n";

    vertices.push_front(50);
    vertices.push_front(25);

    print_list(vertices, "After push_front");


    // --------------------------------------------------------
    // 4. Emplace Operations
    // --------------------------------------------------------

    std::cout << "\n=== emplace Operations ===\n";

    vertices.emplace_front(10);
    vertices.emplace_back(400);

    print_list(vertices, "After emplace");


    // --------------------------------------------------------
    // 5. Access Front and Back
    // --------------------------------------------------------

    std::cout << "\n=== Front and Back ===\n";

    std::cout << "Front: " << vertices.front() << '\n';

    std::cout << "Back: " << vertices.back() << '\n';


    // --------------------------------------------------------
    // 6. Iterator Traversal
    // --------------------------------------------------------

    std::cout << "\n=== Forward Iterator ===\n";

    for (auto iterator = vertices.begin();
         iterator != vertices.end();
         ++iterator)
    {
        std::cout << "Vertex: " << *iterator << '\n';
    }


    // --------------------------------------------------------
    // 7. Reverse Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Reverse Iterator ===\n";

    for (auto iterator = vertices.rbegin();
         iterator != vertices.rend();
         ++iterator)
    {
        std::cout << "Vertex: " << *iterator << '\n';
    }


    // --------------------------------------------------------
    // 8. Insert at an Iterator Position
    // --------------------------------------------------------

    std::cout << "\n=== Insert at Position ===\n";

    auto position = vertices.begin();

    std::advance(position, 3);

    vertices.insert(position, 999);

    print_list(vertices, "After Insertion");


    // --------------------------------------------------------
    // 9. Erase at an Iterator Position
    // --------------------------------------------------------

    std::cout << "\n=== Erase at Position ===\n";

    position = vertices.begin();

    std::advance(position, 3);

    vertices.erase(position);

    print_list(vertices, "After Erasure");


    // --------------------------------------------------------
    // 10. Remove Elements by Value
    // --------------------------------------------------------

    std::cout << "\n=== remove() ===\n";

    vertices.remove(200);

    print_list(vertices, "After remove(200)");


    // --------------------------------------------------------
    // 11. Stable Iterators During Insertion
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Stability ===\n";

    std::list<std::uint32_t> iterator_test{100, 200, 300};

    auto saved_iterator = std::next(iterator_test.begin());

    std::cout << "Saved iterator initially points to: "
              << *saved_iterator << '\n';

    iterator_test.push_front(50);

    iterator_test.push_back(400);

    std::cout << "Saved iterator after insertions: "
              << *saved_iterator << '\n';


    // --------------------------------------------------------
    // 12. Reverse List
    // --------------------------------------------------------

    std::cout << "\n=== reverse() ===\n";

    vertices.reverse();

    print_list(vertices, "After reverse");


    // --------------------------------------------------------
    // 13. Sort List
    // --------------------------------------------------------

    std::cout << "\n=== sort() ===\n";

    vertices.sort();

    print_list(vertices, "After sort");


    // --------------------------------------------------------
    // 14. Remove First and Last
    // --------------------------------------------------------

    std::cout << "\n=== pop_front() and pop_back() ===\n";

    vertices.pop_front();

    vertices.pop_back();

    print_list(vertices, "After Removing Both Ends");


    // --------------------------------------------------------
    // 15. Clear List
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    vertices.clear();

    print_list(vertices, "After clear");


    // --------------------------------------------------------
    // 16. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}