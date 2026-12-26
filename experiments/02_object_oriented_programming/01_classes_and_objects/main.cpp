#include <cstddef>
#include <iostream>

// ==========================================
// Class Declaration
// ==========================================

class GraphStats {

public:

    // Data members
    std::size_t vertex_count{0};
    std::size_t edge_count{0};

    // Member function declaration
    void print_information() const;

    void add_edge();
};


// ==========================================
// Member Function Definitions
// ==========================================

void GraphStats::print_information() const {

    std::cout << "Vertices: "
              << vertex_count << '\n';

    std::cout << "Edges: "
              << edge_count << '\n';
}


void GraphStats::add_edge() {

    ++edge_count;
}


// ==========================================
// Main Function
// ==========================================

int main() {

    // ==========================================
    // 1. Create First Object
    // ==========================================

    std::cout << "=== First Graph Object ===\n";

    GraphStats graph_a;

    graph_a.vertex_count = 6;
    graph_a.edge_count = 6;

    graph_a.print_information();


    // ==========================================
    // 2. Create Second Object
    // ==========================================

    std::cout << "\n=== Second Graph Object ===\n";

    GraphStats graph_b;

    graph_b.vertex_count = 100;
    graph_b.edge_count = 250;

    graph_b.print_information();


    // ==========================================
    // 3. Modify First Object
    // ==========================================

    std::cout << "\n=== Modify First Object ===\n";

    graph_a.add_edge();

    graph_a.print_information();


    // ==========================================
    // 4. Verify Object Independence
    // ==========================================

    std::cout << "\n=== Verify Object Independence ===\n";

    std::cout << "Graph A edges: "
              << graph_a.edge_count << '\n';

    std::cout << "Graph B edges: "
              << graph_b.edge_count << '\n';


    return 0;
}