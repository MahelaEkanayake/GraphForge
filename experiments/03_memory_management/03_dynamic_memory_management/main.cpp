#include <iostream>
#include <cstddef>

// ============================================================
// Single Dynamic Object
// ============================================================

class GraphVertex
{
private:
    std::size_t id_;

public:
    explicit GraphVertex(std::size_t id)
        : id_(id)
    {
        std::cout << "[CONSTRUCTOR] Vertex "
                  << id_ << '\n';
    }

    ~GraphVertex()
    {
        std::cout << "[DESTRUCTOR] Vertex "
                  << id_ << '\n';
    }

    void inspect() const
    {
        std::cout << "Vertex ID: " << id_ << '\n';
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Single Dynamic Allocation
    // --------------------------------------------------------

    std::cout << "=== Single Dynamic Allocation ===\n";

    int* vertex_count = new int(100);

    std::cout << "Vertex count: "
              << *vertex_count << '\n';

    delete vertex_count;

    vertex_count = nullptr;

    std::cout << "Single allocation released\n";


    // --------------------------------------------------------
    // 2. Dynamic Array Allocation
    // --------------------------------------------------------

    std::cout << "\n=== Dynamic Array Allocation ===\n";

    constexpr std::size_t vertex_count_array = 5;

    int* vertex_ids = new int[vertex_count_array]{};

    for (std::size_t i = 0; i < vertex_count_array; ++i)
    {
        vertex_ids[i] = static_cast<int>((i + 1) * 100);
    }

    for (std::size_t i = 0; i < vertex_count_array; ++i)
    {
        std::cout << "Vertex[" << i << "] = "
                  << vertex_ids[i] << '\n';
    }

    delete[] vertex_ids;

    vertex_ids = nullptr;

    std::cout << "Dynamic array released\n";


    // --------------------------------------------------------
    // 3. Dynamic Object with Constructor and Destructor
    // --------------------------------------------------------

    std::cout << "\n=== Dynamic Object Lifetime ===\n";

    GraphVertex* vertex = new GraphVertex(42);

    vertex->inspect();

    std::cout << "Destroying vertex\n";

    delete vertex;

    vertex = nullptr;


    // --------------------------------------------------------
    // 4. Delete nullptr
    // --------------------------------------------------------

    std::cout << "\n=== Null Pointer Deletion ===\n";

    int* empty_pointer = nullptr;

    delete empty_pointer;

    std::cout << "Deleting nullptr is safe\n";


    // --------------------------------------------------------
    // 5. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}