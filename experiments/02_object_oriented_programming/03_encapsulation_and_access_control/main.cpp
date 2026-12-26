#include <cstddef>
#include <iostream>

class GraphStats {

public:

    // Parameterized constructor
    GraphStats(std::size_t vertices, std::size_t edges)
        : vertex_count_(vertices),
          edge_count_(edges)
    {
    }

    // Read-only accessor
    std::size_t vertex_count() const noexcept {
        return vertex_count_;
    }

    // Read-only accessor
    std::size_t edge_count() const noexcept {
        return edge_count_;
    }

    // Controlled modification
    void record_edge() noexcept {
        ++edge_count_;
    }

    // Display information
    void print_information() const {

        std::cout << "Vertices: "
                  << vertex_count_ << '\n';

        std::cout << "Edges: "
                  << edge_count_ << '\n';
    }

private:

    // Internal state
    std::size_t vertex_count_;

    std::size_t edge_count_;

};


int main() {

    // ==========================================
    // 1. Create Object
    // ==========================================

    std::cout << "=== Create Graph ===\n";

    GraphStats graph_a(6, 6);

    graph_a.print_information();


    // ==========================================
    // 2. Access Through Getters
    // ==========================================

    std::cout << "\n=== Public Interface ===\n";

    std::cout << "Vertices: "
              << graph_a.vertex_count() << '\n';

    std::cout << "Edges: "
              << graph_a.edge_count() << '\n';


    // ==========================================
    // 3. Controlled Modification
    // ==========================================

    std::cout << "\n=== Controlled Modification ===\n";

    graph_a.record_edge();

    graph_a.print_information();


    // ==========================================
    // 4. Object Independence
    // ==========================================

    std::cout << "\n=== Independent Objects ===\n";

    GraphStats graph_b(100, 250);

    std::cout << "Graph A edges: "
              << graph_a.edge_count() << '\n';

    std::cout << "Graph B edges: "
              << graph_b.edge_count() << '\n';


    return 0;
}