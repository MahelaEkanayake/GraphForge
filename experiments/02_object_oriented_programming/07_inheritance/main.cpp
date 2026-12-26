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
    GraphAlgorithm(const std::string& name, std::size_t vertex_count)
        : name_(name),
          vertex_count_(vertex_count)
    {
        std::cout << "GraphAlgorithm constructed: "
                  << name_ << '\n';
    }

    ~GraphAlgorithm()
    {
        std::cout << "GraphAlgorithm destroyed: "
                  << name_ << '\n';
    }

    const std::string& get_name() const noexcept
    {
        return name_;
    }

    void print_graph_info() const
    {
        std::cout << "Algorithm: " << name_ << '\n';
        std::cout << "Vertices: " << vertex_count_ << '\n';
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
        std::cout << "BFSAlgorithm constructed\n";
    }

    ~BFSAlgorithm()
    {
        std::cout << "BFSAlgorithm destroyed\n";
    }

    void execute() const
    {
        std::cout << "\nExecuting BFS\n";

        // Access inherited public function.
        std::cout << "Algorithm name: " << get_name() << '\n';

        // Access inherited protected member.
        std::cout << "Graph vertices: " << vertex_count_ << '\n';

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
        std::cout << "PageRankAlgorithm constructed\n";
    }

    ~PageRankAlgorithm()
    {
        std::cout << "PageRankAlgorithm destroyed\n";
    }

    void calculate() const
    {
        std::cout << "\nCalculating PageRank\n";

        std::cout << "Algorithm name: " << get_name() << '\n';

        std::cout << "Graph vertices: " << vertex_count_ << '\n';

        std::cout << "Iterations: " << iterations_ << '\n';
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "=== BFS Algorithm ===\n";

    {
        BFSAlgorithm bfs("Breadth-First Search", 100, 0);

        std::cout << "\n=== Inherited Function ===\n";

        // print_graph_info() belongs to GraphAlgorithm.
        // BFSAlgorithm inherits this public function.
        bfs.print_graph_info();

        bfs.execute();

        std::cout << "\nLeaving BFS scope\n";
    }

    std::cout << "\n=== PageRank Algorithm ===\n";

    {
        PageRankAlgorithm pagerank("PageRank", 1000, 50);

        std::cout << "\n=== Inherited Function ===\n";

        pagerank.print_graph_info();

        pagerank.calculate();

        std::cout << "\nLeaving PageRank scope\n";
    }

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}