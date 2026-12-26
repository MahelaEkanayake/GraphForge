#include <cstddef>
#include <iostream>

class GraphConfig {

public:

    // ==========================================
    // Member Functions
    // ==========================================

    GraphConfig& set_vertex_count(std::size_t vertex_count) {

        this->vertex_count_ = vertex_count;

        return *this;
    }


    GraphConfig& set_edge_count(std::size_t edge_count) {

        this->edge_count_ = edge_count;

        return *this;
    }


    GraphConfig& set_directed(bool directed) {

        this->directed_ = directed;

        return *this;
    }


    // ==========================================
    // Getter Functions
    // ==========================================

    std::size_t vertex_count() const noexcept {

        return this->vertex_count_;
    }


    std::size_t edge_count() const noexcept {

        return this->edge_count_;
    }


    bool is_directed() const noexcept {

        return this->directed_;
    }


    // ==========================================
    // Identify Current Object
    // ==========================================

    bool is_same_object(const GraphConfig& other) const noexcept {

        return this == &other;
    }


    // ==========================================
    // Print Information
    // ==========================================

    void print_information() const {

        std::cout << "Vertices: "
                  << this->vertex_count_ << '\n';

        std::cout << "Edges: "
                  << this->edge_count_ << '\n';

        std::cout << "Directed: "
                  << std::boolalpha
                  << this->directed_ << '\n';
    }


private:

    std::size_t vertex_count_{0};

    std::size_t edge_count_{0};

    bool directed_{true};

};


int main() {

    // ==========================================
    // 1. Create Object
    // ==========================================

    std::cout << "=== Create Graph Configuration ===\n";

    GraphConfig graph;


    // ==========================================
    // 2. Use Setters
    // ==========================================

    std::cout << "\n=== Configure Graph ===\n";

    graph.set_vertex_count(100)
         .set_edge_count(500)
         .set_directed(true);

    graph.print_information();


    // ==========================================
    // 3. Access Through Getters
    // ==========================================

    std::cout << "\n=== Getters ===\n";

    std::cout << "Vertex count: "
              << graph.vertex_count() << '\n';

    std::cout << "Edge count: "
              << graph.edge_count() << '\n';

    std::cout << "Directed: "
              << graph.is_directed() << '\n';


    // ==========================================
    // 4. Create Another Object
    // ==========================================

    std::cout << "\n=== Another Configuration ===\n";

    GraphConfig another_graph;

    another_graph.set_vertex_count(10)
                 .set_edge_count(20)
                 .set_directed(false);

    another_graph.print_information();


    // ==========================================
    // 5. Test Object Identity
    // ==========================================

    std::cout << "\n=== Object Identity ===\n";

    std::cout << "Graph compared with itself: "
              << graph.is_same_object(graph) << '\n';

    std::cout << "Graph compared with another graph: "
              << graph.is_same_object(another_graph) << '\n';


    return 0;
}