#include <iostream>
#include <string>
#include <cstddef>

// ============================================================
// Abstract Base Class
// ============================================================

class GraphAlgorithm
{
private:
    std::string name_;

protected:
    std::size_t vertex_count_;

public:
    GraphAlgorithm(
        const std::string& name,
        std::size_t vertex_count
    )
        : name_(name),
          vertex_count_(vertex_count)
    {
        std::cout << "GraphAlgorithm constructed: "
                  << name_ << '\n';
    }

    // Pure virtual function.
    // Every concrete algorithm must implement this.
    virtual void execute() const = 0;

    // Common implementation shared by all algorithms.
    void print_information() const
    {
        std::cout << "Algorithm: " << name_ << '\n';
        std::cout << "Vertices: " << vertex_count_ << '\n';
    }

    const std::string& get_name() const noexcept
    {
        return name_;
    }

    virtual ~GraphAlgorithm() = default;
};


// ============================================================
// Derived Class 1: BFS
// ============================================================

class BFSAlgorithm : public GraphAlgorithm
{
private:
    std::size_t start_vertex_;

public:
    BFSAlgorithm(
        const std::string& name,
        std::size_t vertex_count,
        std::size_t start_vertex
    )
        : GraphAlgorithm(name, vertex_count),
          start_vertex_(start_vertex)
    {
    }

    void execute() const override
    {
        std::cout << "\nExecuting BFS\n";

        std::cout << "Starting vertex: "
                  << start_vertex_ << '\n';

        std::cout << "Vertices to process: "
                  << vertex_count_ << '\n';
    }
};


// ============================================================
// Derived Class 2: PageRank
// ============================================================

class PageRankAlgorithm : public GraphAlgorithm
{
private:
    std::size_t iterations_;

public:
    PageRankAlgorithm(
        const std::string& name,
        std::size_t vertex_count,
        std::size_t iterations
    )
        : GraphAlgorithm(name, vertex_count),
          iterations_(iterations)
    {
    }

    void execute() const override
    {
        std::cout << "\nExecuting PageRank\n";

        std::cout << "Iterations: "
                  << iterations_ << '\n';

        std::cout << "Vertices to process: "
                  << vertex_count_ << '\n';
    }
};


// ============================================================
// Function Using the Abstract Interface
// ============================================================

void run_algorithm(const GraphAlgorithm& algorithm)
{
    std::cout << "\n=== Running Algorithm ===\n";

    algorithm.print_information();

    algorithm.execute();
}


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "=== Create Concrete Algorithms ===\n";

    BFSAlgorithm bfs("BFS", 100, 0);

    PageRankAlgorithm pagerank("PageRank", 1000, 50);


    std::cout << "\n=== Execute Through Abstract Interface ===\n";

    run_algorithm(bfs);

    run_algorithm(pagerank);


    std::cout << "\n=== Abstract Class Demonstration ===\n";

    // Uncomment this line to observe the compilation error.
    // GraphAlgorithm generic("Generic", 100);

    std::cout << "GraphAlgorithm cannot be instantiated directly.\n";

    return 0;
}