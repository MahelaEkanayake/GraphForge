#include <iostream>
#include <deque>
#include <cstdint>
#include <cstddef>
#include <iterator>

// ============================================================
// Utility: Print Deque
// ============================================================

void print_deque(
    const std::deque<std::uint32_t>& vertices,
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
    // 1. Create Empty Deque
    // --------------------------------------------------------

    std::cout << "=== Create Empty Deque ===\n";

    std::deque<std::uint32_t> vertices;

    print_deque(vertices, "Initial Deque");


    // --------------------------------------------------------
    // 2. Insert At Back
    // --------------------------------------------------------

    std::cout << "\n=== push_back() ===\n";

    vertices.push_back(100);
    vertices.push_back(200);
    vertices.push_back(300);

    print_deque(vertices, "After push_back");


    // --------------------------------------------------------
    // 3. Insert At Front
    // --------------------------------------------------------

    std::cout << "\n=== push_front() ===\n";

    vertices.push_front(50);
    vertices.push_front(25);

    print_deque(vertices, "After push_front");


    // --------------------------------------------------------
    // 4. Insert Using emplace
    // --------------------------------------------------------

    std::cout << "\n=== emplace_front() and emplace_back() ===\n";

    vertices.emplace_front(10);
    vertices.emplace_back(400);

    print_deque(vertices, "After emplace operations");


    // --------------------------------------------------------
    // 5. Random Access
    // --------------------------------------------------------

    std::cout << "\n=== Random Access ===\n";

    std::cout << "First element: "
              << vertices[0] << '\n';

    std::cout << "Third element: "
              << vertices.at(2) << '\n';


    // --------------------------------------------------------
    // 6. Front and Back
    // --------------------------------------------------------

    std::cout << "\n=== Front and Back ===\n";

    std::cout << "Front: " << vertices.front() << '\n';

    std::cout << "Back: " << vertices.back() << '\n';


    // --------------------------------------------------------
    // 7. Remove From Front
    // --------------------------------------------------------

    std::cout << "\n=== pop_front() ===\n";

    vertices.pop_front();

    print_deque(vertices, "After pop_front");


    // --------------------------------------------------------
    // 8. Remove From Back
    // --------------------------------------------------------

    std::cout << "\n=== pop_back() ===\n";

    vertices.pop_back();

    print_deque(vertices, "After pop_back");


    // --------------------------------------------------------
    // 9. Insert In The Middle
    // --------------------------------------------------------

    std::cout << "\n=== Insert In Middle ===\n";

    auto position = vertices.begin() + 2;

    vertices.insert(position, 999);

    print_deque(vertices, "After middle insertion");


    // --------------------------------------------------------
    // 10. Erase From The Middle
    // --------------------------------------------------------

    std::cout << "\n=== Erase From Middle ===\n";

    position = vertices.begin() + 2;

    vertices.erase(position);

    print_deque(vertices, "After middle erasure");


    // --------------------------------------------------------
    // 11. Iterator-Based Traversal
    // --------------------------------------------------------

    std::cout << "\n=== Iterator Traversal ===\n";

    for (auto iterator = vertices.begin();
         iterator != vertices.end();
         ++iterator)
    {
        std::cout << "Vertex ID: " << *iterator << '\n';
    }


    // --------------------------------------------------------
    // 12. Clear Deque
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    vertices.clear();

    print_deque(vertices, "After clear");


    // --------------------------------------------------------
    // 13. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}