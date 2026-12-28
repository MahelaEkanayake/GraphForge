#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <utility>
#include <type_traits>
#include <cstddef>


// ============================================================
// 1. MOVE-ONLY GRAPH TASK
// ============================================================

class MoveOnlyTask
{
private:

    std::string name_;

    std::unique_ptr<int[]> payload_;

    std::size_t size_;


public:

    // --------------------------------------------------------
    // Constructor
    // --------------------------------------------------------

    MoveOnlyTask(std::string name, std::size_t size)
        : name_(std::move(name)),
          payload_(
              size > 0
                  ? std::make_unique<int[]>(size)
                  : nullptr
          ),
          size_(size)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            payload_[i] = static_cast<int>((i + 1) * 10);
        }
    }


    // --------------------------------------------------------
    // Delete copying
    // --------------------------------------------------------

    MoveOnlyTask(const MoveOnlyTask&) = delete;

    MoveOnlyTask& operator=(const MoveOnlyTask&) = delete;


    // --------------------------------------------------------
    // Move constructor
    // --------------------------------------------------------

    MoveOnlyTask(MoveOnlyTask&& other) noexcept
        : name_(std::move(other.name_)),
          payload_(std::move(other.payload_)),
          size_(std::exchange(other.size_, 0))
    {
        other.name_.clear();
    }


    // --------------------------------------------------------
    // Move assignment
    // --------------------------------------------------------

    MoveOnlyTask& operator=(MoveOnlyTask&& other) noexcept
    {
        if (this != &other)
        {
            name_ = std::move(other.name_);

            payload_ = std::move(other.payload_);

            size_ = std::exchange(other.size_, 0);

            other.name_.clear();
        }

        return *this;
    }


    // --------------------------------------------------------
    // Accessors
    // --------------------------------------------------------

    const std::string& name() const noexcept
    {
        return name_;
    }


    std::size_t size() const noexcept
    {
        return size_;
    }


    const void* data_address() const noexcept
    {
        return static_cast<const void*>(payload_.get());
    }


    bool empty() const noexcept
    {
        return size_ == 0;
    }


    bool invariant() const noexcept
    {
        return (size_ == 0) == (payload_ == nullptr);
    }


    // --------------------------------------------------------
    // Display
    // --------------------------------------------------------

    void display() const
    {
        std::cout
            << "Task: " << name_
            << " | Size: " << size_
            << " | Data: " << data_address()
            << " | Values: ";

        if (empty())
        {
            std::cout << "<empty>";
        }
        else
        {
            for (std::size_t i = 0; i < size_; ++i)
            {
                std::cout << payload_[i] << ' ';
            }
        }

        std::cout << '\n';
    }
};


// ============================================================
// 2. GRAPH NODE
// ============================================================

struct GraphNode
{
    int id;

    std::string label;


    GraphNode(int node_id, std::string node_label)
        : id(node_id),
          label(std::move(node_label))
    {
    }


    void display() const
    {
        std::cout
            << "Node ID: " << id
            << " | Label: " << label
            << '\n';
    }
};


// ============================================================
// 3. FUNCTION THAT TAKES OWNERSHIP
// ============================================================

void consume_node(std::unique_ptr<GraphNode> node)
{
    std::cout << "Function received ownership\n";

    if (node)
    {
        node->display();
    }

    std::cout << "Function finished processing node\n";
}


// ============================================================
// 4. COMPILE-TIME VALIDATION
// ============================================================

// MoveOnlyTask

static_assert(!std::is_copy_constructible_v<MoveOnlyTask>);

static_assert(!std::is_copy_assignable_v<MoveOnlyTask>);

static_assert(std::is_move_constructible_v<MoveOnlyTask>);

static_assert(std::is_move_assignable_v<MoveOnlyTask>);

static_assert(std::is_nothrow_move_constructible_v<MoveOnlyTask>);

static_assert(std::is_nothrow_move_assignable_v<MoveOnlyTask>);


// unique_ptr

static_assert(
    !std::is_copy_constructible_v<std::unique_ptr<int>>
);

static_assert(
    std::is_move_constructible_v<std::unique_ptr<int>>
);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: UNIQUE POINTER OWNERSHIP
    // --------------------------------------------------------

    std::cout << "=== UNIQUE POINTER OWNERSHIP ===\n";

    auto source = std::make_unique<int>(42);

    std::cout
        << "Source owns resource: "
        << (source != nullptr)
        << '\n';

    auto destination = std::move(source);

    std::cout
        << "Source is nullptr: "
        << (source == nullptr)
        << '\n';

    std::cout
        << "Destination owns resource: "
        << (destination != nullptr)
        << '\n';

    std::cout
        << "Destination value: "
        << *destination
        << '\n';


    // --------------------------------------------------------
    // TEST 2: MOVE-ONLY TASK CONSTRUCTION
    // --------------------------------------------------------

    std::cout << "\n=== MOVE-ONLY TASK CONSTRUCTION ===\n";

    MoveOnlyTask source_task("degree-analysis", 4);

    const void* original_address =
        source_task.data_address();

    source_task.display();


    // Transfer ownership.

    MoveOnlyTask destination_task(
        std::move(source_task)
    );


    std::cout << "\nAfter move:\n";

    destination_task.display();

    source_task.display();


    std::cout
        << "Original allocation transferred: "
        << (
            destination_task.data_address() ==
            original_address
        )
        << '\n';


    // --------------------------------------------------------
    // TEST 3: MOVE-ONLY TASK ASSIGNMENT
    // --------------------------------------------------------

    std::cout << "\n=== MOVE-ONLY TASK ASSIGNMENT ===\n";

    MoveOnlyTask old_task("old-task", 2);

    old_task.display();

    old_task = std::move(destination_task);

    std::cout << "After move assignment:\n";

    old_task.display();

    destination_task.display();


    std::cout
        << "Moved-from task is empty: "
        << destination_task.empty()
        << '\n';


    // --------------------------------------------------------
    // TEST 4: VECTOR OF MOVE-ONLY OBJECTS
    // --------------------------------------------------------

    std::cout << "\n=== VECTOR OF UNIQUE POINTERS ===\n";

    std::vector<std::unique_ptr<GraphNode>> nodes;

    nodes.emplace_back(
        std::make_unique<GraphNode>(0, "root")
    );

    nodes.emplace_back(
        std::make_unique<GraphNode>(1, "left")
    );

    nodes.emplace_back(
        std::make_unique<GraphNode>(2, "right")
    );


    std::cout
        << "Vector size: "
        << nodes.size()
        << '\n';


    std::cout << "Graph nodes:\n";

    for (const auto& node : nodes)
    {
        node->display();
    }


    // Transfer ownership of the first node.

    auto detached_node = std::move(nodes[0]);


    std::cout
        << "First vector entry is nullptr: "
        << (nodes[0] == nullptr)
        << '\n';


    std::cout << "Detached node:\n";

    detached_node->display();


    // --------------------------------------------------------
    // TEST 5: TRANSFERRING OWNERSHIP TO A FUNCTION
    // --------------------------------------------------------

    std::cout << "\n=== FUNCTION OWNERSHIP TRANSFER ===\n";

    auto node_owner =
        std::make_unique<GraphNode>(5, "worker-node");


    std::cout
        << "Before function call: "
        << (node_owner != nullptr)
        << '\n';


    consume_node(std::move(node_owner));


    std::cout
        << "After function call, owner is nullptr: "
        << (node_owner == nullptr)
        << '\n';


    // --------------------------------------------------------
    // TEST 6: MOVE-ONLY TYPE VALIDATION
    // --------------------------------------------------------

    std::cout << "\n=== MOVE-ONLY TYPE VALIDATION ===\n";

    std::cout
        << "Task copy constructible: "
        << std::is_copy_constructible_v<MoveOnlyTask>
        << '\n';

    std::cout
        << "Task move constructible: "
        << std::is_move_constructible_v<MoveOnlyTask>
        << '\n';

    std::cout
        << "Task copy assignable: "
        << std::is_copy_assignable_v<MoveOnlyTask>
        << '\n';

    std::cout
        << "Task move assignable: "
        << std::is_move_assignable_v<MoveOnlyTask>
        << '\n';

    std::cout
        << "Task invariant preserved: "
        << old_task.invariant()
        << '\n';

    std::cout
        << "Moved-from task invariant preserved: "
        << destination_task.invariant()
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}