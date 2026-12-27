#include <algorithm>
#include <iostream>
#include <iterator>
#include <numeric>
#include <vector>

// =============================================================
// GRAPH NODE STRUCTURE
// =============================================================

struct Node
{
    int id;
    int degree;
    double weight;
};

void print_nodes(const std::vector<Node>& nodes)
{
    for (const auto& node : nodes)
    {
        std::cout << "Node " << node.id
                  << " | Degree: " << node.degree
                  << " | Weight: " << node.weight
                  << '\n';
    }
}

int main()
{
    // =========================================================
    // INPUT DATA
    // =========================================================

    std::vector<Node> nodes{
        {1, 2, 0.5},
        {2, 5, 1.2},
        {3, 1, 0.8},
        {4, 7, 2.0},
        {5, 3, 1.5},
        {6, 4, 0.9}
    };


    // =========================================================
    // EXPERIMENT 1: COUNT_IF
    // =========================================================

    std::cout << "\n=== COUNT_IF: HIGH-DEGREE NODES ===\n";

    const int minimum_degree = 3;

    const auto high_degree_count = std::count_if(
        nodes.begin(),
        nodes.end(),
        [minimum_degree](const Node& node)
        {
            return node.degree >= minimum_degree;
        }
    );

    std::cout << "Minimum degree: "
              << minimum_degree << '\n';

    std::cout << "High-degree nodes: "
              << high_degree_count << '\n';


    // =========================================================
    // EXPERIMENT 2: FIND_IF
    // =========================================================

    std::cout << "\n=== FIND_IF: FIRST HIGH-DEGREE NODE ===\n";

    const int search_degree = 6;

    const auto found = std::find_if(
        nodes.begin(),
        nodes.end(),
        [search_degree](const Node& node)
        {
            return node.degree >= search_degree;
        }
    );

    if (found != nodes.end())
    {
        std::cout << "Found node ID: "
                  << found->id << '\n';

        std::cout << "Node degree: "
                  << found->degree << '\n';
    }
    else
    {
        std::cout << "No qualifying node found.\n";
    }


    // =========================================================
    // EXPERIMENT 3: TRANSFORM
    // =========================================================

    std::cout << "\n=== TRANSFORM: SCALED NODE SCORES ===\n";

    const double score_scale = 1.5;

    std::vector<double> scores;

    scores.reserve(nodes.size());

    std::transform(
        nodes.begin(),
        nodes.end(),
        std::back_inserter(scores),
        [score_scale](const Node& node)
        {
            return node.degree * score_scale;
        }
    );

    std::cout << "Scaled scores: ";

    for (const double score : scores)
    {
        std::cout << score << ' ';
    }

    std::cout << '\n';


    // =========================================================
    // EXPERIMENT 4: SORT
    // =========================================================

    std::cout << "\n=== SORT: DESCENDING NODE DEGREE ===\n";

    std::vector<Node> sorted_nodes = nodes;

    std::sort(
        sorted_nodes.begin(),
        sorted_nodes.end(),
        [](const Node& left, const Node& right)
        {
            return left.degree > right.degree;
        }
    );

    print_nodes(sorted_nodes);


    // =========================================================
    // EXPERIMENT 5: REMOVE_IF + ERASE
    // =========================================================

    std::cout << "\n=== REMOVE_IF: PRUNE LOW-DEGREE NODES ===\n";

    std::vector<Node> filtered_nodes = nodes;

    const auto new_end = std::remove_if(
        filtered_nodes.begin(),
        filtered_nodes.end(),
        [minimum_degree](const Node& node)
        {
            return node.degree < minimum_degree;
        }
    );

    filtered_nodes.erase(new_end, filtered_nodes.end());

    std::cout << "Remaining nodes: "
              << filtered_nodes.size() << '\n';

    print_nodes(filtered_nodes);


    // =========================================================
    // EXPERIMENT 6: ACCUMULATE
    // =========================================================

    std::cout << "\n=== ACCUMULATE: WEIGHTED GRAPH SCORE ===\n";

    const double weight_scale = 2.0;

    const double total_score = std::accumulate(
        nodes.begin(),
        nodes.end(),
        0.0,
        [weight_scale](double total, const Node& node)
        {
            return total +
                   node.degree * node.weight * weight_scale;
        }
    );

    std::cout << "Weighted graph score: "
              << total_score << '\n';


    // =========================================================
    // EXPERIMENT 7: FOR_EACH WITH REFERENCE CAPTURE
    // =========================================================

    std::cout << "\n=== FOR_EACH: NODE PROCESSING STATISTICS ===\n";

    int processed_nodes = 0;
    int qualifying_nodes = 0;

    std::for_each(
        nodes.begin(),
        nodes.end(),
        [&](const Node& node)
        {
            ++processed_nodes;

            if (node.degree >= minimum_degree)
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
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}