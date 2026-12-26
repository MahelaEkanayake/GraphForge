#include <cstddef>
#include <iostream>

class GraphConfig {

public:

    // ==========================================
    // Static Data Member
    // Shared by every object
    // ==========================================

    inline static std::size_t default_vertex_limit_ = 1000000;


    // ==========================================
    // Constructor
    // ==========================================

    explicit GraphConfig(std::size_t vertex_count)
        : vertex_count_(vertex_count)
    {
    }


    // ==========================================
    // Instance Member Function
    // ==========================================

    std::size_t vertex_count() const noexcept {

        return vertex_count_;
    }


    bool is_within_limit() const noexcept {

        return vertex_count_ <= default_vertex_limit_;
    }


    // ==========================================
    // Static Member Functions
    // ==========================================

    static void set_default_vertex_limit(std::size_t limit) {

        default_vertex_limit_ = limit;
    }


    static std::size_t default_vertex_limit() noexcept {

        return default_vertex_limit_;
    }


    static void print_default_configuration() {

        std::cout << "Default vertex limit: "
                  << default_vertex_limit_ << '\n';
    }


private:

    // Instance Data Member
    std::size_t vertex_count_;

};


int main() {

    // ==========================================
    // 1. Initial Static Configuration
    // ==========================================

    std::cout << "=== Initial Configuration ===\n";

    GraphConfig::print_default_configuration();


    // ==========================================
    // 2. Create Two Objects
    // ==========================================

    std::cout << "\n=== Create Graph Objects ===\n";

    GraphConfig graph_a(500000);

    GraphConfig graph_b(2000000);

    std::cout << "Graph A vertices: "
              << graph_a.vertex_count() << '\n';

    std::cout << "Graph B vertices: "
              << graph_b.vertex_count() << '\n';


    // ==========================================
    // 3. Check Shared Configuration
    // ==========================================

    std::cout << "\n=== Initial Validation ===\n";

    std::cout << std::boolalpha;

    std::cout << "Graph A valid: "
              << graph_a.is_within_limit() << '\n';

    std::cout << "Graph B valid: "
              << graph_b.is_within_limit() << '\n';


    // ==========================================
    // 4. Modify Static Configuration
    // ==========================================

    std::cout << "\n=== Modify Shared Configuration ===\n";

    GraphConfig::set_default_vertex_limit(3000000);

    GraphConfig::print_default_configuration();


    // ==========================================
    // 5. Validate Both Objects Again
    // ==========================================

    std::cout << "\n=== Updated Validation ===\n";

    std::cout << "Graph A valid: "
              << graph_a.is_within_limit() << '\n';

    std::cout << "Graph B valid: "
              << graph_b.is_within_limit() << '\n';


    // ==========================================
    // 6. Access Static Member Through Object
    // ==========================================

    std::cout << "\n=== Shared State Verification ===\n";

    std::cout << "Graph A sees limit: "
              << graph_a.default_vertex_limit() << '\n';

    std::cout << "Graph B sees limit: "
              << graph_b.default_vertex_limit() << '\n';

    return 0;
}