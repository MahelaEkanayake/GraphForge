#include <iostream>
#include <string>
#include <cstddef>

// ============================================================
// Base Class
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
    }

    // Virtual function
    virtual void execute() const
    {
        std::cout << "Executing generic graph algorithm\n";
    }

    // Safe base-class destruction for polymorphic use.
    virtual ~GraphAlgorithm() = default;

    const std::string& get_name() const noexcept
    {
        return name_;
    }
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

    // Override the base-class implementation
    void execute() const override
    {
        std::cout << "\nExecuting Breadth-First Search\n";

        std::cout << "Algorithm: " << get_name() << '\n';

        std::cout << "Vertices: " << vertex_count_ << '\n';

        std::cout << "Starting vertex: " << start_vertex_ << '\n';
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

    // Override the base-class implementation
    void execute() const override
    {
        std::cout << "\nExecuting PageRank\n";

        std::cout << "Algorithm: " << get_name() << '\n';

        std::cout << "Vertices: " << vertex_count_ << '\n';

        std::cout << "Iterations: " << iterations_ << '\n';
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    BFSAlgorithm bfs("BFS", 100, 0);

    PageRankAlgorithm pagerank("PageRank", 1000, 50);

    std::cout << "=== Direct Object Calls ===\n";

    bfs.execute();

    pagerank.execute();


    std::cout << "\n=== Polymorphism Through Base References ===\n";

    GraphAlgorithm& algorithm1 = bfs;
    GraphAlgorithm& algorithm2 = pagerank;

    algorithm1.execute();

    algorithm2.execute();


    std::cout << "\n=== Base Class Interface ===\n";

    std::cout << "Algorithm 1: "
              << algorithm1.get_name() << '\n';

    std::cout << "Algorithm 2: "
              << algorithm2.get_name() << '\n';

    return 0;
}