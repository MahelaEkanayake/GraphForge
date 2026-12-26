#include <iostream>
#include <map>
#include <set>
#include <queue>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <functional>
#include <cstdint>
#include <cstddef>
#include <string>
#include <utility>


// ============================================================
// 1. VERTEX STRUCTURE
// ============================================================

struct Vertex
{
    std::uint32_t id;
    std::uint32_t degree;
};


// ============================================================
// 2. CUSTOM VERTEX COMPARATOR
// ============================================================

struct VertexIdCompare
{
    bool operator()(
        const Vertex& a,
        const Vertex& b
    ) const noexcept
    {
        return a.id < b.id;
    }
};


// ============================================================
// 3. TASK STRUCTURE
// ============================================================

struct Task
{
    std::uint32_t id;
    int priority;
};


// ============================================================
// 4. CUSTOM TASK COMPARATOR
// ============================================================

struct TaskCompare
{
    bool operator()(
        const Task& a,
        const Task& b
    ) const noexcept
    {
        if (a.priority != b.priority)
        {
            return a.priority < b.priority;
        }

        return a.id > b.id;
    }
};


// ============================================================
// 5. COMPOSITE VERTEX KEY
// ============================================================

struct VertexKey
{
    std::uint32_t partition;
    std::uint32_t local_id;
};


// ============================================================
// 6. CUSTOM HASH FUNCTION
// ============================================================

struct VertexKeyHash
{
    std::size_t operator()(
        const VertexKey& key
    ) const noexcept
    {
        const std::uint64_t packed =
            (static_cast<std::uint64_t>(key.partition) << 32)
            | key.local_id;

        return std::hash<std::uint64_t>{}(packed);
    }
};


// ============================================================
// 7. CUSTOM EQUALITY PREDICATE
// ============================================================

struct VertexKeyEqual
{
    bool operator()(
        const VertexKey& a,
        const VertexKey& b
    ) const noexcept
    {
        return a.partition == b.partition
            && a.local_id == b.local_id;
    }
};


// ============================================================
// 8. CONSTANT HASH — COLLISION DEMONSTRATION
// ============================================================

struct ConstantHash
{
    std::size_t operator()(
        const VertexKey&
    ) const noexcept
    {
        return 0;
    }
};


// ============================================================
// 9. MAIN
// ============================================================

int main()
{
    // --------------------------------------------------------
    // A. MAP WITH DESCENDING ORDER
    // --------------------------------------------------------

    std::cout << "=== MAP: DESCENDING ORDER ===\n";

    std::map<int, std::string, std::greater<int>> priorities;

    priorities.emplace(10, "Low");
    priorities.emplace(30, "High");
    priorities.emplace(20, "Medium");

    for (const auto& [priority, name] : priorities)
    {
        std::cout << priority << " -> "
                  << name << '\n';
    }


    // --------------------------------------------------------
    // B. SET WITH CUSTOM VERTEX COMPARATOR
    // --------------------------------------------------------

    std::cout << "\n=== SET: CUSTOM VERTEX COMPARATOR ===\n";

    std::set<Vertex, VertexIdCompare> vertices;

    vertices.insert({300, 5});
    vertices.insert({100, 10});
    vertices.insert({200, 8});
    vertices.insert({400, 12});

    for (const auto& vertex : vertices)
    {
        std::cout << "Vertex ID: "
                  << vertex.id
                  << ", Degree: "
                  << vertex.degree
                  << '\n';
    }


    // --------------------------------------------------------
    // C. SET DUPLICATE DETECTION
    // --------------------------------------------------------

    std::cout << "\n=== SET: COMPARATOR EQUIVALENCE ===\n";

    auto [iterator, inserted] =
        vertices.insert({200, 99});

    std::cout << "Insertion successful: "
              << std::boolalpha
              << inserted << '\n';

    std::cout << "Existing vertex degree: "
              << iterator->degree << '\n';


    // --------------------------------------------------------
    // D. FIND USING CUSTOM COMPARATOR
    // --------------------------------------------------------

    std::cout << "\n=== SET: CUSTOM LOOKUP ===\n";

    auto found = vertices.find({300, 0});

    if (found != vertices.end())
    {
        std::cout << "Found vertex: "
                  << found->id
                  << ", Degree: "
                  << found->degree
                  << '\n';
    }


    // --------------------------------------------------------
    // E. PRIORITY QUEUE WITH CUSTOM COMPARATOR
    // --------------------------------------------------------

    std::cout << "\n=== PRIORITY QUEUE: CUSTOM ORDER ===\n";

    std::priority_queue<
        Task,
        std::vector<Task>,
        TaskCompare
    > task_queue;

    task_queue.push({101, 5});
    task_queue.push({102, 5});
    task_queue.push({103, 3});
    task_queue.push({104, 8});
    task_queue.push({105, 3});

    while (!task_queue.empty())
    {
        const Task& task = task_queue.top();

        std::cout << "Task ID: "
                  << task.id
                  << ", Priority: "
                  << task.priority
                  << '\n';

        task_queue.pop();
    }


    // --------------------------------------------------------
    // F. UNORDERED MAP WITH CUSTOM HASH AND EQUALITY
    // --------------------------------------------------------

    std::cout << "\n=== UNORDERED MAP: CUSTOM HASH ===\n";

    std::unordered_map<
        VertexKey,
        std::uint32_t,
        VertexKeyHash,
        VertexKeyEqual
    > external_to_internal;

    external_to_internal.emplace(
        VertexKey{1, 100},
        0
    );

    external_to_internal.emplace(
        VertexKey{1, 200},
        1
    );

    external_to_internal.emplace(
        VertexKey{2, 100},
        2
    );

    std::cout << "Mapping size: "
              << external_to_internal.size()
              << '\n';

    VertexKey search_key{1, 200};

    auto map_result = external_to_internal.find(search_key);

    if (map_result != external_to_internal.end())
    {
        std::cout << "Found internal ID: "
                  << map_result->second
                  << '\n';
    }


    // --------------------------------------------------------
    // G. DUPLICATE KEY DETECTION
    // --------------------------------------------------------

    std::cout << "\n=== UNORDERED MAP: DUPLICATE KEY ===\n";

    auto [map_iterator, map_inserted] =
        external_to_internal.emplace(
            VertexKey{1, 100},
            999
        );

    std::cout << "Insertion successful: "
              << map_inserted << '\n';

    std::cout << "Existing internal ID: "
              << map_iterator->second
              << '\n';


    // --------------------------------------------------------
    // H. UNORDERED SET WITH CUSTOM HASH
    // --------------------------------------------------------

    std::cout << "\n=== UNORDERED SET: CUSTOM HASH ===\n";

    std::unordered_set<
        VertexKey,
        VertexKeyHash,
        VertexKeyEqual
    > external_vertices;

    external_vertices.insert({1, 100});
    external_vertices.insert({1, 200});
    external_vertices.insert({2, 100});
    external_vertices.insert({1, 100});

    std::cout << "Unique vertex count: "
              << external_vertices.size()
              << '\n';

    std::cout << "Contains {1, 200}: "
              << external_vertices.contains({1, 200})
              << '\n';


    // --------------------------------------------------------
    // I. DELIBERATE HASH COLLISIONS
    // --------------------------------------------------------

    std::cout << "\n=== DELIBERATE HASH COLLISIONS ===\n";

    std::unordered_set<
        VertexKey,
        ConstantHash,
        VertexKeyEqual
    > collision_demo;

    collision_demo.insert({1, 100});
    collision_demo.insert({1, 200});
    collision_demo.insert({2, 100});

    std::cout << "Number of elements: "
              << collision_demo.size()
              << '\n';

    std::cout << "Bucket count: "
              << collision_demo.bucket_count()
              << '\n';

    std::cout << "Bucket containing all keys: "
              << collision_demo.bucket({1, 100})
              << '\n';

    std::cout << "Elements in that bucket: "
              << collision_demo.bucket_size(
                     collision_demo.bucket({1, 100})
                 )
              << '\n';


    // --------------------------------------------------------
    // J. FINISHED
    // --------------------------------------------------------

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}