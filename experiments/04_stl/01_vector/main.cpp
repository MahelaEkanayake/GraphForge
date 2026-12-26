#include <iostream>
#include <vector>
#include <cstdint>
#include <stdexcept>

// ============================================================
// Utility: Print Vector Information
// ============================================================

void print_vector(
    const std::vector<std::uint32_t>& vertices,
    const char* label
)
{
    std::cout << "\n=== " << label << " ===\n";

    std::cout << "Size: " << vertices.size() << '\n';

    std::cout << "Capacity: " << vertices.capacity() << '\n';

    std::cout << "Elements: ";

    for (std::uint32_t vertex : vertices)
    {
        std::cout << vertex << " ";
    }

    if (vertices.empty())
    {
        std::cout << "<empty>";
    }

    std::cout << '\n';
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Create Empty Vector
    // --------------------------------------------------------

    std::cout << "=== Create Empty Vector ===\n";

    std::vector<std::uint32_t> vertices;

    print_vector(vertices, "Initial Vector");


    // --------------------------------------------------------
    // 2. Add Elements Using push_back()
    // --------------------------------------------------------

    std::cout << "\n=== push_back() ===\n";

    vertices.push_back(100);
    vertices.push_back(200);
    vertices.push_back(300);

    print_vector(vertices, "After push_back");


    // --------------------------------------------------------
    // 3. Add Element Using emplace_back()
    // --------------------------------------------------------

    std::cout << "\n=== emplace_back() ===\n";

    vertices.emplace_back(400);
    vertices.emplace_back(500);

    print_vector(vertices, "After emplace_back");


    // --------------------------------------------------------
    // 4. Access Elements Using []
    // --------------------------------------------------------

    std::cout << "\n=== Array-Style Access ===\n";

    std::cout << "First vertex: " << vertices[0] << '\n';

    std::cout << "Third vertex: " << vertices[2] << '\n';


    // --------------------------------------------------------
    // 5. Access Elements Using at()
    // --------------------------------------------------------

    std::cout << "\n=== Bounds-Checked Access ===\n";

    std::cout << "Last vertex: "
              << vertices.at(vertices.size() - 1) << '\n';


    // --------------------------------------------------------
    // 6. Front and Back
    // --------------------------------------------------------

    std::cout << "\n=== Front and Back ===\n";

    std::cout << "Front: " << vertices.front() << '\n';

    std::cout << "Back: " << vertices.back() << '\n';


    // --------------------------------------------------------
    // 7. Reserve Capacity
    // --------------------------------------------------------

    std::cout << "\n=== reserve() ===\n";

    vertices.reserve(100);

    print_vector(vertices, "After reserve(100)");


    // --------------------------------------------------------
    // 8. Resize Vector
    // --------------------------------------------------------

    std::cout << "\n=== resize() ===\n";

    vertices.resize(8);

    print_vector(vertices, "After resize(8)");


    // --------------------------------------------------------
    // 9. Remove Last Element
    // --------------------------------------------------------

    std::cout << "\n=== pop_back() ===\n";

    vertices.pop_back();

    print_vector(vertices, "After pop_back");


    // --------------------------------------------------------
    // 10. Clear Vector
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    vertices.clear();

    print_vector(vertices, "After clear");


    // --------------------------------------------------------
    // 11. Verify Capacity
    // --------------------------------------------------------

    std::cout << "\n=== Capacity After clear() ===\n";

    std::cout << "Size: " << vertices.size() << '\n';

    std::cout << "Capacity: " << vertices.capacity() << '\n';


    // --------------------------------------------------------
    // 12. Reuse Vector
    // --------------------------------------------------------

    std::cout << "\n=== Reuse Vector ===\n";

    vertices.push_back(1000);
    vertices.push_back(2000);

    print_vector(vertices, "Reused Vector");


    // --------------------------------------------------------
    // 13. Range-Based Iteration
    // --------------------------------------------------------

    std::cout << "\n=== Range-Based Iteration ===\n";

    for (const auto& vertex : vertices)
    {
        std::cout << "Vertex ID: " << vertex << '\n';
    }


    // --------------------------------------------------------
    // 14. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}