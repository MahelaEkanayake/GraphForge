#include <iostream>
#include <map>
#include <cstdint>
#include <string>

// ============================================================
// Utility: Print Map
// ============================================================

void print_map(
    const std::map<std::uint32_t, std::uint32_t>& degrees,
    const char* label
)
{
    std::cout << "\n=== " << label << " ===\n";

    std::cout << "Size: " << degrees.size() << '\n';

    for (const auto& [vertex_id, degree] : degrees)
    {
        std::cout << "Vertex " << vertex_id
                  << " -> Degree " << degree << '\n';
    }

    if (degrees.empty())
    {
        std::cout << "<empty>\n";
    }
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Create Empty Map
    // --------------------------------------------------------

    std::cout << "=== Create Empty Map ===\n";

    std::map<std::uint32_t, std::uint32_t> vertex_degrees;

    std::cout << "Initial size: "
              << vertex_degrees.size() << '\n';


    // --------------------------------------------------------
    // 2. Insert Entries
    // --------------------------------------------------------

    std::cout << "\n=== Insert Entries ===\n";

    vertex_degrees.insert({300, 8});
    vertex_degrees.insert({100, 5});
    vertex_degrees.insert({200, 12});

    print_map(vertex_degrees, "After insert");


    // --------------------------------------------------------
    // 3. Insert Using operator[]
    // --------------------------------------------------------

    std::cout << "\n=== operator[] ===\n";

    vertex_degrees[400] = 20;

    print_map(vertex_degrees, "After operator[] insertion");


    // --------------------------------------------------------
    // 4. Duplicate Key
    // --------------------------------------------------------

    std::cout << "\n=== Duplicate Key ===\n";

    auto [iterator, inserted] =
        vertex_degrees.insert({100, 999});

    std::cout << "Insertion successful: "
              << std::boolalpha << inserted << '\n';

    std::cout << "Existing value: "
              << iterator->second << '\n';

    print_map(vertex_degrees, "After duplicate insertion");


    // --------------------------------------------------------
    // 5. Insert or Assign
    // --------------------------------------------------------

    std::cout << "\n=== insert_or_assign() ===\n";

    vertex_degrees.insert_or_assign(100, 999);

    print_map(vertex_degrees, "After insert_or_assign");


    // --------------------------------------------------------
    // 6. Access Using at()
    // --------------------------------------------------------

    std::cout << "\n=== at() ===\n";

    std::cout << "Degree of vertex 200: "
              << vertex_degrees.at(200) << '\n';


    // --------------------------------------------------------
    // 7. Find Key
    // --------------------------------------------------------

    std::cout << "\n=== find() ===\n";

    auto found = vertex_degrees.find(300);

    if (found != vertex_degrees.end())
    {
        std::cout << "Found vertex: "
                  << found->first << '\n';

        std::cout << "Degree: "
                  << found->second << '\n';
    }


    // --------------------------------------------------------
    // 8. Check Key Existence
    // --------------------------------------------------------

    std::cout << "\n=== contains() ===\n";

    std::cout << "Vertex 100 exists: "
              << vertex_degrees.contains(100) << '\n';

    std::cout << "Vertex 900 exists: "
              << vertex_degrees.contains(900) << '\n';


    // --------------------------------------------------------
    // 9. Lower Bound
    // --------------------------------------------------------

    std::cout << "\n=== lower_bound() ===\n";

    auto lower = vertex_degrees.lower_bound(200);

    if (lower != vertex_degrees.end())
    {
        std::cout << "First key >= 200: "
                  << lower->first << '\n';
    }


    // --------------------------------------------------------
    // 10. Upper Bound
    // --------------------------------------------------------

    std::cout << "\n=== upper_bound() ===\n";

    auto upper = vertex_degrees.upper_bound(200);

    if (upper != vertex_degrees.end())
    {
        std::cout << "First key > 200: "
                  << upper->first << '\n';
    }


    // --------------------------------------------------------
    // 11. Range Query
    // --------------------------------------------------------

    std::cout << "\n=== Range Query: [100, 400) ===\n";

    auto range_start = vertex_degrees.lower_bound(100);

    auto range_end = vertex_degrees.lower_bound(400);

    for (auto current = range_start;
         current != range_end;
         ++current)
    {
        std::cout << current->first
                  << " -> "
                  << current->second << '\n';
    }


    // --------------------------------------------------------
    // 12. Erase Entry
    // --------------------------------------------------------

    std::cout << "\n=== erase() ===\n";

    vertex_degrees.erase(200);

    print_map(vertex_degrees, "After erasing vertex 200");


    // --------------------------------------------------------
    // 13. Structured Binding
    // --------------------------------------------------------

    std::cout << "\n=== Structured Binding ===\n";

    for (const auto& [vertex, degree] : vertex_degrees)
    {
        std::cout << vertex << " has degree "
                  << degree << '\n';
    }


    // --------------------------------------------------------
    // 14. Clear Map
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    vertex_degrees.clear();

    std::cout << "Final size: "
              << vertex_degrees.size() << '\n';


    // --------------------------------------------------------
    // 15. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}