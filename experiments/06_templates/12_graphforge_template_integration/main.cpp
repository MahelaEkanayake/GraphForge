#include "graphforge/graph.hpp"

#include <iostream>
#include <string>
#include <type_traits>
#include <cstddef>


using namespace graphforge;


// ============================================================
// COMPILE-TIME VALIDATION
// ============================================================

static_assert(Numeric<int>);

static_assert(Numeric<double>);

static_assert(!Numeric<bool>);

static_assert(!Numeric<std::string>);


static_assert(
    all_numeric_v<int, double, std::size_t>
);

static_assert(
    !all_numeric_v<int, std::string>
);


static_assert(GraphMetric<DegreeMetric>);

static_assert(GraphMetric<CentralityMetric>);

static_assert(!GraphMetric<Node>);


static_assert(
    std::constructible_from<
        Node,
        int,
        std::string,
        std::size_t
    >
);


constexpr auto compile_time_node_ids =
    make_node_ids<4>();

static_assert(compile_time_node_ids.size() == 4);

static_assert(compile_time_node_ids[0] == 0);

static_assert(compile_time_node_ids[3] == 3);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: GRAPH NODE STORAGE
    // --------------------------------------------------------

    std::cout << "=== CONSTRAINED GRAPH STORAGE ===\n";

    Graph graph;

    graph.emplace_node(
        0,
        std::string{"root"},
        std::size_t{2}
    );

    graph.emplace_node(
        1,
        std::string{"left"},
        std::size_t{3}
    );

    graph.emplace_node(
        2,
        std::string{"right"},
        std::size_t{4}
    );

    graph.emplace_node(
        3,
        std::string{"leaf"},
        std::size_t{2}
    );


    for (std::size_t i = 0; i < graph.size(); ++i)
    {
        const Node& node = graph.at(i);

        std::cout
            << "Node ID: " << node.id
            << " | Label: " << node.label
            << " | Degree: " << node.degree
            << '\n';
    }


    std::cout
        << "Node count: "
        << graph.size() << '\n';

    std::cout
        << "Total degree: "
        << graph.total_degree() << '\n';


    // --------------------------------------------------------
    // TEST 2: NUMERIC METRIC SERIES
    // --------------------------------------------------------

    std::cout << "\n=== NUMERIC METRIC SERIES ===\n";

    MetricSeries<std::size_t> degree_series;

    degree_series.add(2);
    degree_series.add(3);
    degree_series.add(4);
    degree_series.add(2);


    MetricSeries<double> centrality_series;

    centrality_series.add(0.25);
    centrality_series.add(0.50);
    centrality_series.add(0.75);


    std::cout
        << "Degree samples: "
        << degree_series.size() << '\n';

    std::cout
        << "Degree sum: "
        << degree_series.sum() << '\n';

    std::cout
        << "Degree average: "
        << degree_series.average() << '\n';

    std::cout
        << "Centrality average: "
        << centrality_series.average() << '\n';


    // --------------------------------------------------------
    // TEST 3: FOLD-BASED AGGREGATION
    // --------------------------------------------------------

    std::cout << "\n=== FOLD-BASED AGGREGATION ===\n";

    std::cout
        << "Degree fold sum: "
        << sum_values(2, 3, 4, 2) << '\n';

    std::cout
        << "Mixed numeric fold sum: "
        << sum_values(1, 2.5, 3) << '\n';

    std::cout
        << "All types numeric (int, double, size_t): "
        << all_numeric_v<int, double, std::size_t>
        << '\n';

    std::cout
        << "All types numeric (int, string): "
        << all_numeric_v<int, std::string>
        << '\n';


    // --------------------------------------------------------
    // TEST 4: GRAPH METRIC CONCEPT
    // --------------------------------------------------------

    std::cout << "\n=== GRAPH METRIC CONCEPT ===\n";

    DegreeMetric degree_metric{7};

    CentralityMetric centrality_metric{0.875};


    std::cout
        << "Degree metric: "
        << metric_value(degree_metric) << '\n';

    std::cout
        << "Centrality metric: "
        << metric_value(centrality_metric) << '\n';


    // --------------------------------------------------------
    // TEST 5: PERFECT-FORWARDING OPERATION INVOCATION
    // --------------------------------------------------------

    std::cout << "\n=== PERFECT-FORWARDING INVOCATION ===\n";

    const auto adjusted_degree = invoke_graph_operation(
        [](std::size_t current_degree,
           std::size_t increment)
        {
            return current_degree + increment;
        },
        graph.at(0).degree,
        std::size_t{5}
    );


    std::cout
        << "Degree after adjustment: "
        << adjusted_degree << '\n';


    // --------------------------------------------------------
    // TEST 6: VARIADIC GRAPH EVENT LOGGING
    // --------------------------------------------------------

    std::cout << "\n=== VARIADIC GRAPH EVENT LOGGING ===\n";

    log_event(
        "NODE_ADDED",
        graph.at(0).id,
        graph.at(0).label,
        graph.at(0).degree
    );


    log_event(
        "GRAPH_SUMMARY",
        graph.size(),
        graph.total_degree(),
        degree_series.average()
    );


    // --------------------------------------------------------
    // TEST 7: COMPILE-TIME NODE ID GENERATION
    // --------------------------------------------------------

    std::cout << "\n=== COMPILE-TIME NODE INDEX GENERATION ===\n";

    std::cout
        << "Generated node IDs: ";

    for (std::size_t id : compile_time_node_ids)
    {
        std::cout << id << ' ';
    }

    std::cout << '\n';

    std::cout
        << "Compile-time node count: "
        << compile_time_node_ids.size() << '\n';


    // --------------------------------------------------------
    // TEST 8: COMPILE-TIME VALIDATION
    // --------------------------------------------------------

    std::cout << "\n=== COMPILE-TIME VALIDATION ===\n";

    std::cout
        << "Numeric concept validation: "
        << (
            Numeric<int> &&
            !Numeric<bool> &&
            !Numeric<std::string>
        )
        << '\n';


    std::cout
        << "GraphMetric validation: "
        << (
            GraphMetric<DegreeMetric> &&
            GraphMetric<CentralityMetric> &&
            !GraphMetric<Node>
        )
        << '\n';


    std::cout
        << "Node index validation: "
        << (
            compile_time_node_ids[0] == 0 &&
            compile_time_node_ids[3] == 3
        )
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}