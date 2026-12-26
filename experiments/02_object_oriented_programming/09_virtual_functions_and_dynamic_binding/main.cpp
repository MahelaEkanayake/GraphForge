#include <iostream>

// ============================================================
// Base Class
// ============================================================

class GraphAlgorithm
{
public:

    // Virtual function: supports dynamic binding.
    virtual void execute() const
    {
        std::cout << "GraphAlgorithm::execute()\n";
    }

    // Non-virtual function: uses static binding.
    void print_execution_model() const
    {
        std::cout << "GraphAlgorithm::print_execution_model()\n";
    }

    virtual ~GraphAlgorithm() = default;
};


// ============================================================
// Derived Class: BFS
// ============================================================

class BFSAlgorithm : public GraphAlgorithm
{
public:

    void execute() const override
    {
        std::cout << "BFSAlgorithm::execute()\n";
    }

    // Hides the base-class non-virtual function.
    void print_execution_model() const
    {
        std::cout << "BFSAlgorithm::print_execution_model()\n";
    }
};


// ============================================================
// Derived Class: PageRank
// ============================================================

class PageRankAlgorithm : public GraphAlgorithm
{
public:

    void execute() const override
    {
        std::cout << "PageRankAlgorithm::execute()\n";
    }

    void print_execution_model() const
    {
        std::cout << "PageRankAlgorithm::print_execution_model()\n";
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    BFSAlgorithm bfs;
    PageRankAlgorithm pagerank;

    std::cout << "=== Direct Object Calls ===\n";

    bfs.execute();
    pagerank.execute();

    std::cout << "\n=== Base Pointer: BFS ===\n";

    GraphAlgorithm* algorithm = &bfs;

    algorithm->execute();

    std::cout << "\n=== Base Pointer: PageRank ===\n";

    algorithm = &pagerank;

    algorithm->execute();


    std::cout << "\n=== Virtual vs Non-Virtual ===\n";

    algorithm = &bfs;

    std::cout << "Virtual function:\n";
    algorithm->execute();

    std::cout << "Non-virtual function:\n";
    algorithm->print_execution_model();


    std::cout << "\n=== Direct Derived-Class Call ===\n";

    bfs.print_execution_model();

    return 0;
}