#include <algorithm>
#include <array>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

// =============================================================
// TYPE DEFINITIONS
// =============================================================

using NodeId = std::size_t;

// =============================================================
// GRAPH DATA STRUCTURE
// =============================================================

class Graph
{
private:
    std::vector<std::vector<NodeId>> adjacency_;

public:
    explicit Graph(std::size_t node_count)
        : adjacency_(node_count)
    {
    }

    std::size_t node_count() const noexcept
    {
        return adjacency_.size();
    }

    void add_edge(NodeId source, NodeId destination)
    {
        if (source >= node_count() ||
            destination >= node_count())
        {
            throw std::out_of_range("Invalid node ID");
        }

        if (source == destination)
        {
            throw std::invalid_argument(
                "Self-loops are not supported"
            );
        }

        // Avoid duplicate edges.
        const auto existing = std::find(
            adjacency_[source].begin(),
            adjacency_[source].end(),
            destination
        );

        if (existing != adjacency_[source].end())
        {
            return;
        }

        adjacency_[source].push_back(destination);
        adjacency_[destination].push_back(source);
    }

    const std::vector<NodeId>& neighbours(NodeId id) const
    {
        if (id >= node_count())
        {
            throw std::out_of_range("Invalid node ID");
        }

        return adjacency_[id];
    }

    std::size_t degree(NodeId id) const
    {
        return neighbours(id).size();
    }
};


// =============================================================
// NODE METRICS
// =============================================================

struct NodeMetrics
{
    NodeId id;
    std::size_t degree;
};


// =============================================================
// NODE SCORE
// =============================================================

struct NodeScore
{
    NodeId id;
    double score;
};


// =============================================================
// REUSABLE PREDICATE FACTORY
// =============================================================

auto make_degree_predicate(std::size_t threshold)
{
    return [threshold](const NodeMetrics& node)
    {
        return node.degree >= threshold;
    };
}


// =============================================================
// NODE DISPLAY
// =============================================================

void print_metrics(const std::vector<NodeMetrics>& metrics)
{
    for (const auto& node : metrics)
    {
        std::cout << "Node " << node.id
                  << " | Degree: " << node.degree
                  << '\n';
    }
}


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // STEP 1: CONSTRUCT THE GRAPH
    // =========================================================

    std::cout << "\n=== GRAPH CONSTRUCTION ===\n";

    Graph graph(8);

    const std::array<std::pair<NodeId, NodeId>, 10> edges{{
        {0, 1},
        {0, 2},
        {1, 2},
        {1, 3},
        {2, 4},
        {3, 4},
        {3, 5},
        {4, 5},
        {5, 6},
        {6, 7}
    }};

    for (const auto& [source, destination] : edges)
    {
        graph.add_edge(source, destination);
    }

    std::cout << "Number of nodes: "
              << graph.node_count() << '\n';

    std::cout << "Number of edges: "
              << edges.size() << '\n';


    // =========================================================
    // STEP 2: DISPLAY ADJACENCY LIST
    // =========================================================

    std::cout << "\n=== GRAPH ADJACENCY LIST ===\n";

    for (NodeId id = 0; id < graph.node_count(); ++id)
    {
        std::cout << "Node " << id << ": ";

        for (const NodeId neighbour : graph.neighbours(id))
        {
            std::cout << neighbour << ' ';
        }

        std::cout << "| Degree: "
                  << graph.degree(id) << '\n';
    }


    // =========================================================
    // STEP 3: GENERATE NODE METRICS
    // =========================================================

    std::cout << "\n=== NODE METRICS ===\n";

    std::vector<NodeId> node_ids(graph.node_count());

    std::iota(
        node_ids.begin(),
        node_ids.end(),
        NodeId{0}
    );

    std::vector<NodeMetrics> metrics(graph.node_count());

    // Reference capture: access the existing graph.
    std::transform(
        node_ids.begin(),
        node_ids.end(),
        metrics.begin(),
        [&graph](NodeId id)
        {
            return NodeMetrics{
                id,
                graph.degree(id)
            };
        }
    );

    print_metrics(metrics);


    // =========================================================
    // STEP 4: CREATE REUSABLE DEGREE PREDICATE
    // =========================================================

    std::cout << "\n=== HIGH-DEGREE ANALYSIS ===\n";

    constexpr std::size_t minimum_degree = 3;

    auto is_high_degree = make_degree_predicate(
        minimum_degree
    );

    // Count high-degree nodes.
    const auto high_degree_count = std::count_if(
        metrics.begin(),
        metrics.end(),
        is_high_degree
    );

    std::cout << "Minimum degree: "
              << minimum_degree << '\n';

    std::cout << "High-degree nodes: "
              << high_degree_count << '\n';

    // Find the first high-degree node.
    const auto first_high_degree = std::find_if(
        metrics.begin(),
        metrics.end(),
        is_high_degree
    );

    if (first_high_degree != metrics.end())
    {
        std::cout << "First qualifying node: "
                  << first_high_degree->id << '\n';
    }


    // =========================================================
    // STEP 5: TRANSFORM NODE METRICS INTO SCORES
    // =========================================================

    std::cout << "\n=== NODE SCORING ===\n";

    constexpr double score_scale = 10.0;

    std::vector<NodeScore> scores(metrics.size());

    // Generic lambda + value capture.
    auto calculate_score =
        [score_scale](const auto& node)
        {
            return NodeScore{
                node.id,
                static_cast<double>(node.degree) * score_scale
            };
        };

    std::transform(
        metrics.begin(),
        metrics.end(),
        scores.begin(),
        calculate_score
    );

    for (const auto& score : scores)
    {
        std::cout << "Node " << score.id
                  << " | Score: " << score.score
                  << '\n';
    }


    // =========================================================
    // STEP 6: RANK NODES BY DEGREE
    // =========================================================

    std::cout << "\n=== NODE RANKING ===\n";

    std::vector<NodeMetrics> ranked_nodes = metrics;

    std::sort(
        ranked_nodes.begin(),
        ranked_nodes.end(),
        [](const auto& left, const auto& right)
        {
            if (left.degree != right.degree)
            {
                return left.degree > right.degree;
            }

            // Deterministic tie-breaking.
            return left.id < right.id;
        }
    );

    print_metrics(ranked_nodes);


    // =========================================================
    // STEP 7: FILTER LOW-DEGREE NODES
    // =========================================================

    std::cout << "\n=== NODE FILTERING ===\n";

    std::vector<NodeMetrics> filtered_nodes = metrics;

    // The threshold is captured by value.
    const auto new_end = std::remove_if(
        filtered_nodes.begin(),
        filtered_nodes.end(),
        [minimum_degree](const NodeMetrics& node)
        {
            return node.degree < minimum_degree;
        }
    );

    filtered_nodes.erase(
        new_end,
        filtered_nodes.end()
    );

    std::cout << "Remaining nodes: "
              << filtered_nodes.size() << '\n';

    print_metrics(filtered_nodes);


    // =========================================================
    // STEP 8: CALCULATE GRAPH STATISTICS
    // =========================================================

    std::cout << "\n=== GRAPH STATISTICS ===\n";

    const std::size_t total_degree = std::accumulate(
        metrics.begin(),
        metrics.end(),
        std::size_t{0},
        [](std::size_t total, const auto& node)
        {
            return total + node.degree;
        }
    );

    const double average_degree =
        static_cast<double>(total_degree) /
        static_cast<double>(graph.node_count());

    std::cout << "Total degree: "
              << total_degree << '\n';

    std::cout << "Average degree: "
              << average_degree << '\n';

    std::cout << "Maximum degree: "
              << ranked_nodes.front().degree << '\n';

    // Handshake lemma validation.
    const bool handshake_valid =
        total_degree == 2 * edges.size();

    std::cout << "Handshake lemma valid: "
              << std::boolalpha
              << handshake_valid << '\n';


    // =========================================================
    // STEP 9: PROCESSING STATISTICS
    // =========================================================

    std::cout << "\n=== PROCESSING STATISTICS ===\n";

    std::size_t processed_nodes = 0;
    std::size_t qualifying_nodes = 0;

    // Reference capture for statistics.
    // Value capture for the reusable predicate.
    std::for_each(
        metrics.begin(),
        metrics.end(),
        [&processed_nodes,
         &qualifying_nodes,
         predicate = is_high_degree](const NodeMetrics& node)
        {
            ++processed_nodes;

            if (predicate(node))
            {
                ++qualifying_nodes;
            }
        }
    );

    std::cout << "Processed nodes: "
              << processed_nodes << '\n';

    std::cout << "Qualifying nodes: "
              << qualifying_nodes << '\n';


    // =========================================================
    // STEP 10: OWNED ANALYSIS SNAPSHOT
    // =========================================================

    std::cout << "\n=== OWNED ANALYSIS SNAPSHOT ===\n";

    std::vector<NodeMetrics> snapshot_source = metrics;

    // Move ownership into the closure.
    auto snapshot_reporter =
        [snapshot = std::move(snapshot_source)]()
        {
            return std::accumulate(
                snapshot.begin(),
                snapshot.end(),
                std::size_t{0},
                [](std::size_t total, const NodeMetrics& node)
                {
                    return total + node.degree;
                }
            );
        };

    std::cout << "Snapshot total degree: "
              << snapshot_reporter() << '\n';

    std::cout << "Snapshot source size after move: "
              << snapshot_source.size() << '\n';


    // =========================================================
    // STEP 11: FINAL VALIDATION
    // =========================================================

    std::cout << "\n=== FINAL VALIDATION ===\n";

    const bool analysis_valid =
        graph.node_count() == 8 &&
        edges.size() == 10 &&
        total_degree == 20 &&
        high_degree_count == 5 &&
        filtered_nodes.size() == 5 &&
        processed_nodes == 8 &&
        handshake_valid;

    std::cout << "Graph analysis valid: "
              << analysis_valid << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== GRAPHFORGE ANALYSIS COMPLETED ===\n";

    return analysis_valid ? 0 : 1;
}