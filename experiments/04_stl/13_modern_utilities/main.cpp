#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <optional>
#include <variant>
#include <utility>
#include <tuple>
#include <type_traits>
#include <cstdint>
#include <algorithm>

// ============================================================
// Graph Structures
// ============================================================

struct AddEdge
{
    std::uint32_t source;
    std::uint32_t destination;
    double weight;
};

struct RemoveEdge
{
    std::uint32_t source;
    std::uint32_t destination;
};

struct QueryVertex
{
    std::uint32_t vertex;
};


// ============================================================
// Graph Event Variant
// ============================================================

using GraphEvent = std::variant<
    AddEdge,
    RemoveEdge,
    QueryVertex
>;


// ============================================================
// Optional Vertex Lookup
// ============================================================

std::optional<std::uint32_t> find_vertex(
    const std::vector<std::uint32_t>& vertices,
    std::uint32_t target
)
{
    auto iterator = std::find(
        vertices.begin(),
        vertices.end(),
        target
    );

    if (iterator == vertices.end())
    {
        return std::nullopt;
    }

    return static_cast<std::uint32_t>(
        std::distance(vertices.begin(), iterator)
    );
}


// ============================================================
// String View Processing
// ============================================================

void process_message(std::string_view message)
{
    std::cout << "Message: " << message << '\n';

    std::cout << "Length: "
              << message.size() << '\n';
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. std::pair
    // --------------------------------------------------------

    std::cout << "=== std::pair ===\n";

    std::pair<std::uint32_t, std::uint32_t> edge = {
        10, 20
    };

    std::cout << "Source: "
              << edge.first << '\n';

    std::cout << "Destination: "
              << edge.second << '\n';

    auto [source, destination] = edge;

    std::cout << "Structured binding: "
              << source << " -> "
              << destination << '\n';

    auto another_edge = std::make_pair(30, 40);

    std::cout << "make_pair: "
              << another_edge.first << " -> "
              << another_edge.second << '\n';


    // --------------------------------------------------------
    // 2. std::tuple
    // --------------------------------------------------------

    std::cout << "\n=== std::tuple ===\n";

    std::tuple<
        std::uint32_t,
        std::uint32_t,
        double
    > weighted_edge = {10, 20, 5.75};

    std::cout << "Source: "
              << std::get<0>(weighted_edge) << '\n';

    std::cout << "Destination: "
              << std::get<1>(weighted_edge) << '\n';

    std::cout << "Weight: "
              << std::get<2>(weighted_edge) << '\n';

    auto [tuple_source, tuple_destination, weight] =
        weighted_edge;

    std::cout << "Structured binding: "
              << tuple_source << " -> "
              << tuple_destination
              << ", Weight: " << weight << '\n';

    std::uint32_t s;
    std::uint32_t d;

    std::tie(s, d, std::ignore) = weighted_edge;

    std::cout << "std::tie: "
              << s << " -> " << d << '\n';


    // --------------------------------------------------------
    // 3. std::optional
    // --------------------------------------------------------

    std::cout << "\n=== std::optional ===\n";

    std::optional<int> result = 100;

    if (result.has_value())
    {
        std::cout << "Value exists: "
                  << result.value() << '\n';
    }

    std::cout << "value_or: "
              << result.value_or(0) << '\n';

    result.reset();

    std::cout << "After reset, has value: "
              << result.has_value() << '\n';

    std::cout << "Empty value_or: "
              << result.value_or(-1) << '\n';

    result.emplace(300);

    std::cout << "After emplace: "
              << *result << '\n';


    // --------------------------------------------------------
    // 4. Optional Graph Vertex Lookup
    // --------------------------------------------------------

    std::cout << "\n=== Optional Graph Vertex Lookup ===\n";

    std::vector<std::uint32_t> vertices = {
        100, 200, 300, 400, 500
    };

    auto found = find_vertex(vertices, 300);

    if (found)
    {
        std::cout << "Vertex found at index: "
                  << *found << '\n';
    }
    else
    {
        std::cout << "Vertex not found\n";
    }

    auto missing = find_vertex(vertices, 900);

    if (missing)
    {
        std::cout << "Vertex found at index: "
                  << *missing << '\n';
    }
    else
    {
        std::cout << "Vertex 900 not found\n";
    }


    // --------------------------------------------------------
    // 5. std::variant
    // --------------------------------------------------------

    std::cout << "\n=== std::variant ===\n";

    std::variant<int, double, std::string> value = 100;

    std::cout << "Contains int: "
              << std::holds_alternative<int>(value) << '\n';

    value = 25.75;

    std::cout << "Contains double: "
              << std::holds_alternative<double>(value) << '\n';

    value = std::string("GraphForge");

    std::cout << "Contains string: "
              << std::holds_alternative<std::string>(value)
              << '\n';

    std::cout << "Stored value: "
              << std::get<std::string>(value) << '\n';

    if (auto* integer = std::get_if<int>(&value))
    {
        std::cout << "Integer: " << *integer << '\n';
    }
    else
    {
        std::cout << "Active alternative is not an int\n";
    }

    std::cout << "Using std::visit: ";

    std::visit(
        [](const auto& item)
        {
            std::cout << item << '\n';
        },
        value
    );


    // --------------------------------------------------------
    // 6. GraphEvent Variant
    // --------------------------------------------------------

    std::cout << "\n=== GraphEvent Variant ===\n";

    std::vector<GraphEvent> events;

    events.emplace_back(AddEdge{10, 20, 5.75});

    events.emplace_back(RemoveEdge{20, 30});

    events.emplace_back(QueryVertex{100});

    for (const auto& event : events)
    {
        std::visit(
            [](const auto& operation)
            {
                using T =
                    std::decay_t<decltype(operation)>;

                if constexpr (std::is_same_v<T, AddEdge>)
                {
                    std::cout << "ADD EDGE: "
                              << operation.source << " -> "
                              << operation.destination
                              << ", Weight: "
                              << operation.weight << '\n';
                }
                else if constexpr (
                    std::is_same_v<T, RemoveEdge>
                )
                {
                    std::cout << "REMOVE EDGE: "
                              << operation.source << " -> "
                              << operation.destination << '\n';
                }
                else if constexpr (
                    std::is_same_v<T, QueryVertex>
                )
                {
                    std::cout << "QUERY VERTEX: "
                              << operation.vertex << '\n';
                }
            },
            event
        );
    }


    // --------------------------------------------------------
    // 7. std::string_view
    // --------------------------------------------------------

    std::cout << "\n=== std::string_view ===\n";

    std::string_view message = "GraphForge Engine";

    process_message(message);

    std::cout << "First character: "
              << message.front() << '\n';

    std::cout << "Last character: "
              << message.back() << '\n';

    std::cout << "Substring: "
              << message.substr(0, 10) << '\n';

    std::cout << "Contains Forge: "
              << std::boolalpha
              << (message.find("Forge") != std::string_view::npos)
              << '\n';


    // --------------------------------------------------------
    // 8. String View Without Copying
    // --------------------------------------------------------

    std::cout << "\n=== String View Ownership ===\n";

    std::string owner = "GraphForge";

    std::string_view view = owner;

    std::cout << "Original string: "
              << owner << '\n';

    std::cout << "String view: "
              << view << '\n';

    // The owner remains alive while the view is used.


    // --------------------------------------------------------
    // 9. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}