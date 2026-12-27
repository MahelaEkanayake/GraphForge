#pragma once

#include <array>
#include <concepts>
#include <cstddef>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>


namespace graphforge
{

// ============================================================
// 1. NUMERIC CONCEPT
// ============================================================

template <typename T>
concept Numeric =
    std::is_arithmetic_v<std::remove_cvref_t<T>> &&
    (!std::same_as<std::remove_cvref_t<T>, bool>);


// ============================================================
// 2. COMPILE-TIME NUMERIC TYPE VALIDATION
// ============================================================

template <typename... Types>
inline constexpr bool all_numeric_v =
    (Numeric<Types> && ...);


// ============================================================
// 3. GENERIC NUMERIC AGGREGATION
// ============================================================

template <Numeric... Values>
constexpr double sum_values(const Values&... values) noexcept
{
    return (0.0 + ... + static_cast<double>(values));
}


// ============================================================
// 4. GENERIC EVENT LOGGER
// ============================================================

template <typename... Fields>
void log_event(
    std::string_view event_name,
    const Fields&... fields)
{
    std::cout << "Event: " << event_name;

    ((std::cout << " | " << fields), ...);

    std::cout << '\n';
}


// ============================================================
// 5. GENERIC METRIC SERIES
// ============================================================

template <Numeric T>
class MetricSeries
{
private:

    std::vector<T> values_;

public:

    using value_type = T;


    // --------------------------------------------------------
    // Perfect-forwarding insertion
    // --------------------------------------------------------

    template <typename U>
    requires std::convertible_to<U, T>
    void add(U&& value)
    {
        values_.emplace_back(
            std::forward<U>(value)
        );
    }


    // --------------------------------------------------------
    // Number of stored metrics
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return values_.size();
    }


    // --------------------------------------------------------
    // Sum of metrics
    // --------------------------------------------------------

    double sum() const noexcept
    {
        double total = 0.0;

        for (const T& value : values_)
        {
            total += static_cast<double>(value);
        }

        return total;
    }


    // --------------------------------------------------------
    // Average of metrics
    // --------------------------------------------------------

    double average() const noexcept
    {
        if (values_.empty())
        {
            return 0.0;
        }

        return sum() / static_cast<double>(values_.size());
    }


    // --------------------------------------------------------
    // Read individual metric
    // --------------------------------------------------------

    const T& at(std::size_t index) const
    {
        return values_.at(index);
    }
};


// ============================================================
// 6. GRAPH NODE
// ============================================================

struct Node
{
    int id;

    std::string label;

    std::size_t degree;


    Node(
        int node_id,
        std::string node_label,
        std::size_t node_degree)
        :
        id(node_id),
        label(std::move(node_label)),
        degree(node_degree)
    {
    }
};


// ============================================================
// 7. GRAPH CLASS
// ============================================================

class Graph
{
private:

    std::vector<Node> nodes_;

public:

    // --------------------------------------------------------
    // Perfect-forwarding node insertion
    // --------------------------------------------------------

    template <typename... Args>
    requires std::constructible_from<Node, Args...>
    Node& emplace_node(Args&&... args)
    {
        nodes_.emplace_back(
            std::forward<Args>(args)...
        );

        return nodes_.back();
    }


    // --------------------------------------------------------
    // Number of nodes
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return nodes_.size();
    }


    // --------------------------------------------------------
    // Node access
    // --------------------------------------------------------

    Node& at(std::size_t index)
    {
        return nodes_.at(index);
    }


    const Node& at(std::size_t index) const
    {
        return nodes_.at(index);
    }


    // --------------------------------------------------------
    // Calculate total node degree
    // --------------------------------------------------------

    std::size_t total_degree() const noexcept
    {
        std::size_t total = 0;

        for (const Node& node : nodes_)
        {
            total += node.degree;
        }

        return total;
    }
};


// ============================================================
// 8. GRAPH METRIC CONCEPT
// ============================================================

template <typename T>
concept GraphMetric = requires(const T& metric)
{
    {
        metric.value()
    } -> std::convertible_to<double>;
};


// ============================================================
// 9. GRAPH METRIC TYPES
// ============================================================

struct DegreeMetric
{
    std::size_t degree;

    double value() const noexcept
    {
        return static_cast<double>(degree);
    }
};


struct CentralityMetric
{
    double centrality;

    double value() const noexcept
    {
        return centrality;
    }
};


// ============================================================
// 10. CONSTRAINED METRIC PROCESSOR
// ============================================================

template <GraphMetric T>
double metric_value(const T& metric)
{
    return static_cast<double>(metric.value());
}


// ============================================================
// 11. GENERIC GRAPH OPERATION INVOCATION
// ============================================================

template <typename Callable, typename... Args>
requires std::invocable<Callable, Args...>
decltype(auto) invoke_graph_operation(
    Callable&& callable,
    Args&&... args)
{
    return std::invoke(
        std::forward<Callable>(callable),
        std::forward<Args>(args)...
    );
}


// ============================================================
// 12. COMPILE-TIME NODE ID GENERATION
// ============================================================

template <std::size_t... Indices>
constexpr auto make_node_ids_impl(
    std::index_sequence<Indices...>)
{
    return std::array<std::size_t, sizeof...(Indices)>{
        Indices...
    };
}


template <std::size_t NodeCount>
constexpr auto make_node_ids()
{
    return make_node_ids_impl(
        std::make_index_sequence<NodeCount>{}
    );
}


} // namespace graphforge