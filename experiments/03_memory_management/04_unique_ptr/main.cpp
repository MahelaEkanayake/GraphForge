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
// Non-Owning Access
// ============================================================

void inspect_borrowed(const GraphVertex* vertex)
{
    if (vertex != nullptr)
    {
        std::cout << "[BORROWED ACCESS]\n";

        vertex->inspect();
    }
}


// ============================================================
// Function Receiving Ownership
// ============================================================

void process_owned(std::unique_ptr<GraphVertex> vertex)
{
    std::cout << "[FUNCTION] Received ownership\n";

    vertex->inspect();

    std::cout << "[FUNCTION] Returning\n";

    // The function parameter is destroyed automatically
    // when this function returns.
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Basic Unique Ownership
    // --------------------------------------------------------

    std::cout << "=== Basic Unique Ownership ===\n";

    {
        auto vertex = std::make_unique<GraphVertex>(42);

        vertex->inspect();

        std::cout << "Leaving scope\n";
    }


    // --------------------------------------------------------
    // 2. Ownership Transfer
    // --------------------------------------------------------

    std::cout << "\n=== Ownership Transfer ===\n";

    {
        auto vertex_a = std::make_unique<GraphVertex>(100);

        const GraphVertex* observer = vertex_a.get();

        std::cout << "Source owns vertex: "
                  << static_cast<bool>(vertex_a) << '\n';

        auto vertex_b = std::move(vertex_a);

        std::cout << "Source after move is empty: "
                  << (vertex_a == nullptr) << '\n';

        std::cout << "Destination owns vertex: "
                  << static_cast<bool>(vertex_b) << '\n';

        // observer is non-owning.
        // vertex_b still owns the object.
        inspect_borrowed(observer);

        std::cout << "Leaving ownership-transfer scope\n";
    }


    // --------------------------------------------------------
    // 3. Transfer Ownership to a Function
    // --------------------------------------------------------

    std::cout << "\n=== Ownership Transfer to Function ===\n";

    auto vertex = std::make_unique<GraphVertex>(200);

    process_owned(std::move(vertex));

    std::cout << "Caller pointer is empty: "
              << (vertex == nullptr) << '\n';


    // --------------------------------------------------------
    // 4. Explicit Resource Release Using reset()
    // --------------------------------------------------------

    std::cout << "\n=== Explicit Reset ===\n";

    auto reset_vertex = std::make_unique<GraphVertex>(300);

    std::cout << "Resetting unique_ptr\n";

    reset_vertex.reset();

    std::cout << "Pointer is empty: "
              << (reset_vertex == nullptr) << '\n';


    // --------------------------------------------------------
    // 5. Dynamic Arrays with unique_ptr
    // --------------------------------------------------------

    std::cout << "\n=== Unique Pointer Array ===\n";

    constexpr std::size_t count = 5;

    auto vertex_ids = std::make_unique<std::size_t[]>(count);

    for (std::size_t i = 0; i < count; ++i)
    {
        vertex_ids[i] = (i + 1) * 100;
    }

    for (std::size_t i = 0; i < count; ++i)
    {
        std::cout << "Vertex[" << i << "] = "
                  << vertex_ids[i] << '\n';
    }

    // No delete[] required.


    // --------------------------------------------------------
    // 6. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}