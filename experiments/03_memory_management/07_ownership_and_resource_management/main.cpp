#include <iostream>
#include <memory>
#include <cstddef>

// ============================================================
// Graph
// ============================================================

class Graph
{
private:
    std::size_t vertex_count_;
    std::size_t edge_count_;

public:
    Graph(std::size_t vertices, std::size_t edges)
        : vertex_count_(vertices),
          edge_count_(edges)
    {
        std::cout << "[CONSTRUCTOR] Graph created\n";
    }

    ~Graph()
    {
        std::cout << "[DESTRUCTOR] Graph destroyed\n";
    }

    void add_vertex()
    {
        ++vertex_count_;
    }

    void print_information() const
    {
        std::cout << "Vertices: " << vertex_count_ << '\n';
        std::cout << "Edges: " << edge_count_ << '\n';
    }
};


// ============================================================
// Borrowing: Read-Only Access
// ============================================================

void inspect_graph(const Graph& graph)
{
    std::cout << "\n[READ-ONLY BORROWING]\n";

    graph.print_information();
}


// ============================================================
// Borrowing: Mutable Access
// ============================================================

void modify_graph(Graph& graph)
{
    std::cout << "\n[MUTABLE BORROWING]\n";

    graph.add_vertex();

    graph.print_information();
}


// ============================================================
// Optional Non-Owning Access
// ============================================================

void inspect_optional_graph(const Graph* graph)
{
    std::cout << "\n[OPTIONAL BORROWING]\n";

    if (graph != nullptr)
    {
        graph->print_information();
    }
    else
    {
        std::cout << "No graph supplied\n";
    }
}


// ============================================================
// Exclusive Ownership Transfer
// ============================================================

void consume_graph(std::unique_ptr<Graph> graph)
{
    std::cout << "\n[EXCLUSIVE OWNERSHIP]\n";

    std::cout << "Function received ownership\n";

    graph->print_information();

    std::cout << "Function is finishing\n";

    // Graph is destroyed when this function returns.
}


// ============================================================
// Shared Ownership
// ============================================================

void share_graph(std::shared_ptr<Graph> graph)
{
    std::cout << "\n[SHARED OWNERSHIP]\n";

    std::cout << "Reference count: "
              << graph.use_count() << '\n';

    graph->print_information();
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Exclusive Owner
    // --------------------------------------------------------

    std::cout << "=== Graph Ownership ===\n";

    auto graph = std::make_unique<Graph>(100, 500);


    // --------------------------------------------------------
    // 2. Read-Only Borrowing
    // --------------------------------------------------------

    inspect_graph(*graph);


    // --------------------------------------------------------
    // 3. Mutable Borrowing
    // --------------------------------------------------------

    modify_graph(*graph);


    // --------------------------------------------------------
    // 4. Optional Borrowing
    // --------------------------------------------------------

    inspect_optional_graph(graph.get());

    inspect_optional_graph(nullptr);


    // --------------------------------------------------------
    // 5. Exclusive Ownership Transfer
    // --------------------------------------------------------

    std::cout << "\n=== Transfer Ownership ===\n";

    consume_graph(std::move(graph));

    std::cout << "Caller owns graph: "
              << static_cast<bool>(graph) << '\n';


    // --------------------------------------------------------
    // 6. Shared Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Shared Ownership ===\n";

    auto shared_graph = std::make_shared<Graph>(1000, 5000);

    std::cout << "Before function call: "
              << shared_graph.use_count() << '\n';

    share_graph(shared_graph);

    std::cout << "After function call: "
              << shared_graph.use_count() << '\n';


    // --------------------------------------------------------
    // 7. Release Ownership
    // --------------------------------------------------------

    std::cout << "\n=== Release Shared Ownership ===\n";

    shared_graph.reset();

    std::cout << "Shared ownership released\n";


    // --------------------------------------------------------
    // 8. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}