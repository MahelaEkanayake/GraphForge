#include <iostream>
#include <set>
#include <cstdint>
#include <cstddef>

// ============================================================
// Utility: Print Set
// ============================================================

void print_set(
    const std::set<std::uint32_t>& vertices,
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
    // 1. Create Empty Set
    // --------------------------------------------------------

    std::cout << "=== Create Empty Set ===\n";

    std::set<std::uint32_t> discovered_vertices;

    std::cout << "Initial size: "
              << discovered_vertices.size() << '\n';


    // --------------------------------------------------------
    // 2. Insert Elements
    // --------------------------------------------------------

    std::cout << "\n=== Insert Elements ===\n";

    discovered_vertices.insert(300);
    discovered_vertices.insert(100);
    discovered_vertices.insert(400);
    discovered_vertices.insert(200);

    print_set(discovered_vertices, "After insert");


    // --------------------------------------------------------
    // 3. Duplicate Insertion
    // --------------------------------------------------------

    std::cout << "\n=== Duplicate Insertion ===\n";

    auto [iterator, inserted] =
        discovered_vertices.insert(100);

    std::cout << "Insertion successful: "
              << std::boolalpha << inserted << '\n';

    std::cout << "Existing element: "
              << *iterator << '\n';

    print_set(discovered_vertices, "After duplicate insertion");


    // --------------------------------------------------------
    // 4. Emplace
    // --------------------------------------------------------

    std::cout << "\n=== emplace() ===\n";

    auto [emplace_iterator, emplaced] =
        discovered_vertices.emplace(500);

    std::cout << "Insertion successful: "
              << emplaced << '\n';

    std::cout << "Inserted element: "
              << *emplace_iterator << '\n';

    print_set(discovered_vertices, "After emplace");


    // --------------------------------------------------------
    // 5. Find
    // --------------------------------------------------------

    std::cout << "\n=== find() ===\n";

    auto found = discovered_vertices.find(300);

    if (found != discovered_vertices.end())
    {
        std::cout << "Found vertex: "
                  << *found << '\n';
    }
    else
    {
        std::cout << "Vertex not found\n";
    }


    // --------------------------------------------------------
    // 6. Contains
    // --------------------------------------------------------

    std::cout << "\n=== contains() ===\n";

    std::cout << "Vertex 200 exists: "
              << discovered_vertices.contains(200) << '\n';

    std::cout << "Vertex 900 exists: "
              << discovered_vertices.contains(900) << '\n';


    // --------------------------------------------------------
    // 7. Count
    // --------------------------------------------------------

    std::cout << "\n=== count() ===\n";

    std::cout << "Count of vertex 100: "
              << discovered_vertices.count(100) << '\n';


    // --------------------------------------------------------
    // 8. Lower Bound
    // --------------------------------------------------------

    std::cout << "\n=== lower_bound() ===\n";

    auto lower = discovered_vertices.lower_bound(200);

    if (lower != discovered_vertices.end())
    {
        std::cout << "First element >= 200: "
                  << *lower << '\n';
    }


    // --------------------------------------------------------
    // 9. Upper Bound
    // --------------------------------------------------------

    std::cout << "\n=== upper_bound() ===\n";

    auto upper = discovered_vertices.upper_bound(200);

    if (upper != discovered_vertices.end())
    {
        std::cout << "First element > 200: "
                  << *upper << '\n';
    }


    // --------------------------------------------------------
    // 10. Range Query
    // --------------------------------------------------------

    std::cout << "\n=== Range Query: [100, 400) ===\n";

    auto range_start = discovered_vertices.lower_bound(100);

    auto range_end = discovered_vertices.lower_bound(400);

    for (auto current = range_start;
         current != range_end;
         ++current)
    {
        std::cout << *current << '\n';
    }


    // --------------------------------------------------------
    // 11. Erase Element
    // --------------------------------------------------------

    std::cout << "\n=== erase() ===\n";

    discovered_vertices.erase(200);

    print_set(discovered_vertices, "After erasing vertex 200");


    // --------------------------------------------------------
    // 12. Iterator Stability
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Stability ===\n";

    std::set<std::uint32_t> iterator_test{
        100, 200, 300
    };

    auto saved_iterator = iterator_test.find(200);

    std::cout << "Iterator initially points to: "
              << *saved_iterator << '\n';

    iterator_test.insert(50);
    iterator_test.insert(400);

    std::cout << "Iterator after insertions: "
              << *saved_iterator << '\n';


    // --------------------------------------------------------
    // 13. Erase Using Iterator
    // --------------------------------------------------------

    std::cout << "\n=== Erase Using Iterator ===\n";

    auto erase_position = discovered_vertices.find(300);

    if (erase_position != discovered_vertices.end())
    {
        discovered_vertices.erase(erase_position);
    }

    print_set(discovered_vertices, "After iterator erasure");


    // --------------------------------------------------------
    // 14. Clear Set
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    discovered_vertices.clear();

    std::cout << "Final size: "
              << discovered_vertices.size() << '\n';


    // --------------------------------------------------------
    // 15. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}