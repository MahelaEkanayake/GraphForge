#include <iostream>
#include <string>
#include <cstddef>

// ============================================================
// Graph Data
// ============================================================

struct Graph
{
    std::size_t vertex_count;
};


// ============================================================
// Result Data
// ============================================================

struct AlgorithmResult
{
    std::string algorithm_name;
    std::size_t processed_vertices;
};


// ============================================================
// Interface: Graph Algorithm
// ============================================================

class IGraphAlgorithm
{
public:
    virtual AlgorithmResult execute(const Graph& graph) const = 0;

    virtual ~IGraphAlgorithm() = default;
};


// ============================================================
// Algorithm 1: BFS
// ============================================================

class BFSAlgorithm : public IGraphAlgorithm
{
public:
    AlgorithmResult execute(const Graph& graph) const override
    {
        std::cout << "Executing BFS...\n";

        return {
            "BFS",
            graph.vertex_count
        };
    }
};


// ============================================================
// Algorithm 2: PageRank
// ============================================================

class PageRankAlgorithm : public IGraphAlgorithm
{
public:
    AlgorithmResult execute(const Graph& graph) const override
    {
        std::cout << "Executing PageRank...\n";

        return {
            "PageRank",
            graph.vertex_count
        };
    }
};


// ============================================================
// Interface: Result Exporter
// ============================================================

class IResultExporter
{
public:
    virtual void export_result(const AlgorithmResult& result) const = 0;

    virtual ~IResultExporter() = default;
};


// ============================================================
// Exporter 1: Console
// ============================================================

class ConsoleResultExporter : public IResultExporter
{
public:
    void export_result(const AlgorithmResult& result) const override
    {
        std::cout << "\n[Console Exporter]\n";

        std::cout << "Algorithm: "
                  << result.algorithm_name << '\n';

        std::cout << "Processed vertices: "
                  << result.processed_vertices << '\n';
    }
};


// ============================================================
// Exporter 2: JSON
// ============================================================

class JsonResultExporter : public IResultExporter
{
public:
    void export_result(const AlgorithmResult& result) const override
    {
        std::cout << "\n[JSON Exporter]\n";

        std::cout << "{\n";

        std::cout << "  \"algorithm\": \""
                  << result.algorithm_name << "\",\n";

        std::cout << "  \"processed_vertices\": "
                  << result.processed_vertices << '\n';

        std::cout << "}\n";
    }
};


// ============================================================
// Algorithm Runner
// ============================================================

class AlgorithmRunner
{
private:
    const IGraphAlgorithm& algorithm_;
    const IResultExporter& exporter_;

public:
    AlgorithmRunner(
        const IGraphAlgorithm& algorithm,
        const IResultExporter& exporter
    )
        : algorithm_(algorithm),
          exporter_(exporter)
    {
    }

    void run(const Graph& graph) const
    {
        AlgorithmResult result = algorithm_.execute(graph);

        exporter_.export_result(result);
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    const Graph graph{6};

    BFSAlgorithm bfs;
    PageRankAlgorithm pagerank;

    ConsoleResultExporter console_exporter;
    JsonResultExporter json_exporter;


    std::cout << "=== BFS with Console Exporter ===\n";

    AlgorithmRunner bfs_runner(bfs, console_exporter);

    bfs_runner.run(graph);


    std::cout << "\n=== PageRank with JSON Exporter ===\n";

    AlgorithmRunner pagerank_runner(pagerank, json_exporter);

    pagerank_runner.run(graph);


    std::cout << "\n=== BFS with JSON Exporter ===\n";

    AlgorithmRunner another_bfs_runner(bfs, json_exporter);

    another_bfs_runner.run(graph);


    return 0;
}