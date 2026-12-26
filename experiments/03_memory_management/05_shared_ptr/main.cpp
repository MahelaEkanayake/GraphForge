#include <iostream>
#include <memory>
#include <cstddef>

// ============================================================
// Graph Vertex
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
        std::cout << "Vertex ID: "
                  << id_ << '\n';
    }
};


// ============================================================
// Function Receiving Shared Ownership
// ============================================================

void inspect_shared(std::shared_ptr<GraphVertex> vertex)
{
    std::cout << "\n[FUNCTION] Received shared ownership\n";

    std::cout << "Reference count: "
              << vertex.use_count() << '\n';

    vertex->inspect();

    std::cout << "[FUNCTION] Returning\n";
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Create Shared Object
    // --------------------------------------------------------

    std::cout << "=== Create Shared Object ===\n";

    auto vertex_a = std::make_shared<GraphVertex>(42);

    std::cout << "Reference count: "
              << vertex_a.use_count() << '\n';


    // --------------------------------------------------------
    // 2. Share Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Share Ownership ===\n";

    auto vertex_b = vertex_a;

    std::cout << "After creating vertex_b: "
              << vertex_a.use_count() << '\n';

    auto vertex_c = vertex_b;

    std::cout << "After creating vertex_c: "
              << vertex_a.use_count() << '\n';


    // --------------------------------------------------------
    // 3. Pass Shared Ownership to Function
    // --------------------------------------------------------

    std::cout << "\n=== Function Ownership ===\n";

    inspect_shared(vertex_a);

    std::cout << "Reference count after function returns: "
              << vertex_a.use_count() << '\n';


    // --------------------------------------------------------
    // 4. Release Shared Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Release Shared Ownership ===\n";

    vertex_c.reset();

    std::cout << "After resetting vertex_c: "
              << vertex_a.use_count() << '\n';

    vertex_b.reset();

    std::cout << "After resetting vertex_b: "
              << vertex_a.use_count() << '\n';


    // --------------------------------------------------------
    // 5. Object Remains Alive
    // --------------------------------------------------------

    std::cout << "\n=== Remaining Owner ===\n";

    vertex_a->inspect();

    std::cout << "Reference count: "
              << vertex_a.use_count() << '\n';


    // --------------------------------------------------------
    // 6. Release Final Owner
    // --------------------------------------------------------

    std::cout << "\n=== Release Final Owner ===\n";

    vertex_a.reset();

    std::cout << "All shared owners released\n";


    // --------------------------------------------------------
    // 7. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}