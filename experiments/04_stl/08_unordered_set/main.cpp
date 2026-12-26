#include <iostream>
#include <unordered_set>
#include <cstdint>
#include <cstddef>

// ============================================================
// Utility: Print Unordered Set
// ============================================================

void print_set(
    const std::unordered_set<std::uint32_t>& vertices,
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
    // 1. Create Empty Unordered Set
    // --------------------------------------------------------

    std::cout << "=== Create Empty Unordered Set ===\n";

    std::unordered_set<std::uint32_t> discovered_vertices;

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
    // 8. Bucket Information
    // --------------------------------------------------------

    std::cout << "\n=== Bucket Information ===\n";

    std::cout << "Bucket count: "
              << discovered_vertices.bucket_count() << '\n';

    std::cout << "Load factor: "
              << discovered_vertices.load_factor() << '\n';

    std::cout << "Maximum load factor: "
              << discovered_vertices.max_load_factor() << '\n';

    std::cout << "Bucket for vertex 100: "
              << discovered_vertices.bucket(100) << '\n';


    // --------------------------------------------------------
    // 9. Inspect Bucket Distribution
    // --------------------------------------------------------

    std::cout << "\n=== Bucket Distribution ===\n";

    for (std::size_t i = 0;
         i < discovered_vertices.bucket_count();
         ++i)
    {
        const auto count = discovered_vertices.bucket_size(i);

        if (count > 0)
        {
            std::cout << "Bucket " << i
                      << " contains " << count
                      << " element(s)\n";
        }
    }


    // --------------------------------------------------------
    // 10. Configure Load Factor and Reserve
    // --------------------------------------------------------

    std::cout << "\n=== Load Factor Configuration ===\n";

    discovered_vertices.max_load_factor(0.7f);

    discovered_vertices.reserve(1000);

    std::cout << "New maximum load factor: "
              << discovered_vertices.max_load_factor() << '\n';

    std::cout << "Bucket count after reserve: "
              << discovered_vertices.bucket_count() << '\n';


    // --------------------------------------------------------
    // 11. Insert More Elements
    // --------------------------------------------------------

    std::cout << "\n=== Insert More Elements ===\n";

    for (std::uint32_t i = 0; i < 10; ++i)
    {
        discovered_vertices.insert(1000 + i);
    }

    std::cout << "Final size: "
              << discovered_vertices.size() << '\n';

    std::cout << "Final load factor: "
              << discovered_vertices.load_factor() << '\n';


    // --------------------------------------------------------
    // 12. Erase Element
    // --------------------------------------------------------

    std::cout << "\n=== erase() ===\n";

    discovered_vertices.erase(200);

    std::cout << "Vertex 200 exists: "
              << discovered_vertices.contains(200) << '\n';

    print_set(discovered_vertices, "After erasing vertex 200");


    // --------------------------------------------------------
    // 13. Iterator Traversal
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Traversal ===\n";

    for (auto iterator = discovered_vertices.begin();
         iterator != discovered_vertices.end();
         ++iterator)
    {
        std::cout << "Vertex: " << *iterator << '\n';
    }


    // --------------------------------------------------------
    // 14. Rehash Demonstration
    // --------------------------------------------------------

    std::cout << "\n=== Rehash ===\n";

    std::cout << "Bucket count before rehash: "
              << discovered_vertices.bucket_count() << '\n';

    discovered_vertices.rehash(2000);

    std::cout << "Bucket count after rehash: "
              << discovered_vertices.bucket_count() << '\n';

    std::cout << "Load factor after rehash: "
              << discovered_vertices.load_factor() << '\n';


    // --------------------------------------------------------
    // 15. Clear Set
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    discovered_vertices.clear();

    std::cout << "Final size: "
              << discovered_vertices.size() << '\n';


    // --------------------------------------------------------
    // 16. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}