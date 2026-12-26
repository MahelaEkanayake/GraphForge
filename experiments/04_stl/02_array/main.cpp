#include <iostream>
#include <array>
#include <vector>
#include <cstdint>
#include <cstddef>

// ============================================================
// Utility: Print Array
// ============================================================

void print_array(
    const std::array<std::uint32_t, 5>& vertices,
    const char* label
)
{
    std::cout << "\n=== " << label << " ===\n";

    std::cout << "Size: " << vertices.size() << '\n';

    std::cout << "Elements: ";

    for (std::uint32_t vertex : vertices)
    {
        std::cout << vertex << " ";
    }

    std::cout << '\n';
}


// ============================================================
// Utility: Print Vector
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

    std::cout << '\n';
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Fixed-Size Array
    // --------------------------------------------------------

    std::cout << "=== Fixed-Size Array ===\n";

    std::array<std::uint32_t, 5> vertices{
        100, 200, 300, 400, 500
    };

    print_array(vertices, "Initial Array");


    // --------------------------------------------------------
    // 2. Access Elements
    // --------------------------------------------------------

    std::cout << "\n=== Array Element Access ===\n";

    std::cout << "First vertex: "
              << vertices[0] << '\n';

    std::cout << "Third vertex: "
              << vertices.at(2) << '\n';

    std::cout << "Front: "
              << vertices.front() << '\n';

    std::cout << "Back: "
              << vertices.back() << '\n';


    // --------------------------------------------------------
    // 3. Modify Elements
    // --------------------------------------------------------

    std::cout << "\n=== Modify Array ===\n";

    vertices[0] = 999;

    vertices.at(1) = 888;

    print_array(vertices, "Modified Array");


    // --------------------------------------------------------
    // 4. Fill All Elements
    // --------------------------------------------------------

    std::cout << "\n=== fill() ===\n";

    vertices.fill(1000);

    print_array(vertices, "After fill(1000)");


    // --------------------------------------------------------
    // 5. Zero Initialization
    // --------------------------------------------------------

    std::cout << "\n=== Zero Initialization ===\n";

    std::array<std::uint32_t, 5> empty_vertices{};

    print_array(empty_vertices, "Zero Initialized Array");


    // --------------------------------------------------------
    // 6. Contiguous Storage
    // --------------------------------------------------------

    std::cout << "\n=== Contiguous Storage ===\n";

    std::cout << "Array data address: "
              << static_cast<const void*>(vertices.data())
              << '\n';

    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        std::cout << "Address of element " << i << ": "
                  << static_cast<const void*>(&vertices[i])
                  << '\n';
    }


    // --------------------------------------------------------
    // 7. Compare With Vector
    // --------------------------------------------------------

    std::cout << "\n=== Vector Comparison ===\n";

    std::vector<std::uint32_t> dynamic_vertices{
        100, 200, 300, 400, 500
    };

    print_vector(dynamic_vertices, "Dynamic Vector");

    dynamic_vertices.push_back(600);

    print_vector(dynamic_vertices, "Vector After push_back");


    // --------------------------------------------------------
    // 8. Copy Array
    // --------------------------------------------------------

    std::cout << "\n=== Array Copy ===\n";

    auto copied_vertices = vertices;

    copied_vertices[0] = 777;

    print_array(vertices, "Original Array");

    print_array(copied_vertices, "Copied Array");


    // --------------------------------------------------------
    // 9. Data Access
    // --------------------------------------------------------

    std::cout << "\n=== Raw Data Access ===\n";

    const std::uint32_t* data = vertices.data();

    for (std::size_t i = 0; i < vertices.size(); ++i)
    {
        std::cout << data[i] << " ";
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // 10. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}