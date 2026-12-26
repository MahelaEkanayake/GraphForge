#include <cstddef>
#include <iostream>

class GraphStats {

public:

    std::size_t vertex_count;
    std::size_t edge_count;

    // ==========================================
    // Default Constructor
    // ==========================================

    GraphStats()
        : vertex_count(0),
          edge_count(0)
    {
        std::cout << "Default constructor called\n";
    }


    // ==========================================
    // Parameterized Constructor
    // ==========================================

    GraphStats(std::size_t vertices, std::size_t edges)
        : vertex_count(vertices),
          edge_count(edges)
    {
        std::cout << "Parameterized constructor called\n";
    }


    // ==========================================
    // Destructor
    // ==========================================

    ~GraphStats() {

        std::cout << "Destructor called: "
                  << vertex_count << " vertices, "
                  << edge_count << " edges\n";
    }


    // ==========================================
    // Member Function
    // ==========================================

    void print_information() const {

        std::cout << "Vertices: "
                  << vertex_count << '\n';

        std::cout << "Edges: "
                  << edge_count << '\n';
    }
};


int main() {

    std::cout << "=== Default Constructor ===\n";

    GraphStats empty_graph;

    empty_graph.print_information();


    std::cout << "\n=== Parameterized Constructor ===\n";

    GraphStats graph_a(6, 6);

    graph_a.print_information();


    std::cout << "\n=== Second Graph Object ===\n";

    GraphStats graph_b(100, 250);

    graph_b.print_information();


    std::cout << "\n=== Nested Scope ===\n";

    {

        GraphStats temporary_graph(10, 20);

        temporary_graph.print_information();

        std::cout << "Leaving nested scope\n";
    }


    std::cout << "\n=== Main Function Ending ===\n";

    return 0;
}