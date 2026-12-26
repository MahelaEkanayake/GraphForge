#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>
#include <vector>

namespace graphforge {

class Graph {
public:
    using Vertex = std::uint32_t;
    using Edge = std::pair<Vertex, Vertex>;

    Graph(std::size_t vertex_count, const std::vector<Edge>& edges);

    [[nodiscard]] std::size_t vertex_count() const noexcept;

    [[nodiscard]] std::size_t edge_count() const noexcept;

    [[nodiscard]] std::span<const Vertex> neighbors(Vertex vertex) const;

private:
    std::size_t vertex_count_;

    // CSR representation
    std::vector<std::size_t> offsets_;
    std::vector<Vertex> destinations_;
};

}