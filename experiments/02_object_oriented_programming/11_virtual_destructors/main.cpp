#include <iostream>
#include <memory>
#include <string>

// ============================================================
// Abstract Base Class
// ============================================================

class GraphAlgorithm
{
private:
    std::string name_;

public:
    explicit GraphAlgorithm(const std::string& name)
        : name_(name)
    {
        std::cout << "GraphAlgorithm constructed: "
                  << name_ << '\n';
    }

    virtual void execute() const = 0;

    // Virtual destructor
    virtual ~GraphAlgorithm()
    {
        std::cout << "GraphAlgorithm destroyed: "
                  << name_ << '\n';
    }
};


// ============================================================
// Derived Class: BFS
// ============================================================

class BFSAlgorithm : public GraphAlgorithm
{
public:
    BFSAlgorithm()
        : GraphAlgorithm("BFS")
    {
        std::cout << "BFSAlgorithm constructed\n";
    }

    void execute() const override
    {
        std::cout << "Executing BFS\n";
    }

    ~BFSAlgorithm() override
    {
        std::cout << "BFSAlgorithm destroyed\n";
    }
};


// ============================================================
// Derived Class: PageRank
// ============================================================

class PageRankAlgorithm : public GraphAlgorithm
{
public:
    PageRankAlgorithm()
        : GraphAlgorithm("PageRank")
    {
        std::cout << "PageRankAlgorithm constructed\n";
    }

    void execute() const override
    {
        std::cout << "Executing PageRank\n";
    }

    ~PageRankAlgorithm() override
    {
        std::cout << "PageRankAlgorithm destroyed\n";
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "=== BFS Through Base-Class Unique Pointer ===\n";

    {
        std::unique_ptr<GraphAlgorithm> algorithm =
            std::make_unique<BFSAlgorithm>();

        algorithm->execute();

        std::cout << "Leaving BFS scope\n";
    }

    std::cout << "\n=== PageRank Through Base-Class Unique Pointer ===\n";

    {
        std::unique_ptr<GraphAlgorithm> algorithm =
            std::make_unique<PageRankAlgorithm>();

        algorithm->execute();

        std::cout << "Leaving PageRank scope\n";
    }

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}