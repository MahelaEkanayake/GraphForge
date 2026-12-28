#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iterator>
#include <algorithm>
#include <ranges>
#include <utility>
#include <type_traits>
#include <cstddef>


// ============================================================
// 1. MOVE-AWARE GRAPH TASK
// ============================================================

class GraphTask
{
private:

    int id_;

    std::string operation_;

    std::unique_ptr<int[]> data_;

    std::size_t size_;


public:

    explicit GraphTask(
        int id,
        std::string operation,
        std::size_t size
    )
        : id_(id),
          operation_(std::move(operation)),
          data_(
              size > 0
                  ? std::make_unique<int[]>(size)
                  : nullptr
          ),
          size_(size)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = static_cast<int>((i + 1) * 10);
        }
    }


    // --------------------------------------------------------
    // COPY OPERATIONS
    // --------------------------------------------------------

    GraphTask(const GraphTask&) = delete;

    GraphTask& operator=(const GraphTask&) = delete;


    // --------------------------------------------------------
    // MOVE CONSTRUCTOR
    // --------------------------------------------------------

    GraphTask(GraphTask&& other) noexcept
        : id_(std::exchange(other.id_, 0)),
          operation_(std::move(other.operation_)),
          data_(std::move(other.data_)),
          size_(std::exchange(other.size_, 0))
    {
        other.operation_.clear();
    }


    // --------------------------------------------------------
    // MOVE ASSIGNMENT
    // --------------------------------------------------------

    GraphTask& operator=(GraphTask&& other) noexcept
    {
        if (this != &other)
        {
            id_ = std::exchange(other.id_, 0);

            operation_ = std::move(other.operation_);

            data_ = std::move(other.data_);

            size_ = std::exchange(other.size_, 0);

            other.operation_.clear();
        }

        return *this;
    }


    // --------------------------------------------------------
    // ACCESSORS
    // --------------------------------------------------------

    int id() const noexcept
    {
        return id_;
    }


    const std::string& operation() const noexcept
    {
        return operation_;
    }


    std::size_t size() const noexcept
    {
        return size_;
    }


    bool empty() const noexcept
    {
        return size_ == 0;
    }


    // --------------------------------------------------------
    // CLASS INVARIANT
    // --------------------------------------------------------

    bool invariant() const noexcept
    {
        return (size_ == 0) == (data_ == nullptr);
    }


    // --------------------------------------------------------
    // DISPLAY
    // --------------------------------------------------------

    void display() const
    {
        std::cout
            << "Task ID: " << id_
            << " | Operation: " << operation_
            << " | Size: " << size_
            << " | Data: ";

        if (empty())
        {
            std::cout << "<empty>";
        }
        else
        {
            for (std::size_t i = 0; i < size_; ++i)
            {
                std::cout << data_[i] << ' ';
            }
        }

        std::cout << '\n';
    }
};


// ============================================================
// 2. COMPILE-TIME VALIDATION
// ============================================================

static_assert(!std::is_copy_constructible_v<GraphTask>);

static_assert(!std::is_copy_assignable_v<GraphTask>);

static_assert(std::is_move_constructible_v<GraphTask>);

static_assert(std::is_move_assignable_v<GraphTask>);

static_assert(std::is_nothrow_move_constructible_v<GraphTask>);

static_assert(std::is_nothrow_move_assignable_v<GraphTask>);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: NORMAL ITERATOR
    // --------------------------------------------------------

    std::cout << "=== NORMAL ITERATOR ===\n";

    std::vector<std::string> normal_source{
        "Graph",
        "Forge",
        "Engine"
    };

    auto normal_iterator = normal_source.begin();

    std::cout
        << "Dereference is lvalue reference: "
        << std::is_lvalue_reference_v<
               decltype(*normal_iterator)
           >
        << '\n';

    std::cout
        << "First element: "
        << *normal_iterator
        << '\n';


    // --------------------------------------------------------
    // TEST 2: MOVE ITERATOR
    // --------------------------------------------------------

    std::cout << "\n=== MOVE ITERATOR ===\n";

    auto move_iterator =
        std::make_move_iterator(normal_source.begin());

    std::cout
        << "Dereference is rvalue reference: "
        << std::is_rvalue_reference_v<
               decltype(*move_iterator)
           >
        << '\n';

    std::vector<std::string> move_destination;

    move_destination.reserve(normal_source.size());

    move_destination.insert(
        move_destination.end(),
        std::make_move_iterator(normal_source.begin()),
        std::make_move_iterator(normal_source.end())
    );


    std::cout << "Destination after move:\n";

    for (const auto& item : move_destination)
    {
        std::cout << item << ' ';
    }

    std::cout << '\n';


    std::cout
        << "Source size after element moves: "
        << normal_source.size()
        << '\n';


    // --------------------------------------------------------
    // TEST 3: STD::MOVE ALGORITHM
    // --------------------------------------------------------

    std::cout << "\n=== STD::MOVE ALGORITHM ===\n";

    std::vector<std::string> algorithm_source{
        "Node",
        "Edge",
        "Graph"
    };

    std::vector<std::string> algorithm_destination(
        algorithm_source.size()
    );


    std::move(
        algorithm_source.begin(),
        algorithm_source.end(),
        algorithm_destination.begin()
    );


    std::cout << "Destination:\n";

    for (const auto& item : algorithm_destination)
    {
        std::cout << item << ' ';
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // TEST 4: STD::RANGES::MOVE
    // --------------------------------------------------------

    std::cout << "\n=== STD::RANGES::MOVE ===\n";

    std::vector<std::string> ranges_source{
        "CPU",
        "GPU",
        "FPGA"
    };

    std::vector<std::string> ranges_destination(
        ranges_source.size()
    );


    auto result = std::ranges::move(
        ranges_source,
        ranges_destination.begin()
    );


    std::cout << "Destination:\n";

    for (const auto& item : ranges_destination)
    {
        std::cout << item << ' ';
    }

    std::cout << '\n';

    std::cout
        << "Source range consumed: "
        << (result.in == ranges_source.end())
        << '\n';


    // --------------------------------------------------------
    // TEST 5: MOVE UNIQUE POINTER COLLECTION
    // --------------------------------------------------------

    std::cout << "\n=== MOVE UNIQUE POINTER COLLECTION ===\n";

    std::vector<std::unique_ptr<int>> pointer_source;

    pointer_source.push_back(
        std::make_unique<int>(10)
    );

    pointer_source.push_back(
        std::make_unique<int>(20)
    );

    pointer_source.push_back(
        std::make_unique<int>(30)
    );


    std::vector<std::unique_ptr<int>> pointer_destination;

    pointer_destination.reserve(pointer_source.size());


    pointer_destination.insert(
        pointer_destination.end(),
        std::make_move_iterator(pointer_source.begin()),
        std::make_move_iterator(pointer_source.end())
    );


    std::cout << "Destination values: ";

    for (const auto& pointer : pointer_destination)
    {
        std::cout << *pointer << ' ';
    }

    std::cout << '\n';


    std::cout
        << "Source entries are nullptr: "
        << std::ranges::all_of(
               pointer_source,
               [](const auto& pointer)
               {
                   return pointer == nullptr;
               }
           )
        << '\n';


    // --------------------------------------------------------
    // TEST 6: GRAPHFORGE TASK TRANSFER
    // --------------------------------------------------------

    std::cout << "\n=== GRAPHFORGE TASK TRANSFER ===\n";

    std::vector<GraphTask> pending_tasks;

    pending_tasks.emplace_back(
        1, "degree-analysis", 3
    );

    pending_tasks.emplace_back(
        2, "centrality-analysis", 4
    );

    pending_tasks.emplace_back(
        3, "graph-partitioning", 5
    );


    std::cout << "Pending tasks:\n";

    for (const auto& task : pending_tasks)
    {
        task.display();
    }


    // --------------------------------------------------------
    // TRANSFER TASK OWNERSHIP TO WORKER QUEUE
    // --------------------------------------------------------

    std::vector<GraphTask> worker_tasks;

    worker_tasks.reserve(pending_tasks.size());


    worker_tasks.insert(
        worker_tasks.end(),
        std::make_move_iterator(pending_tasks.begin()),
        std::make_move_iterator(pending_tasks.end())
    );


    // --------------------------------------------------------
    // DISPLAY WORKER TASKS
    // --------------------------------------------------------

    std::cout << "\nWorker tasks after transfer:\n";

    for (const auto& task : worker_tasks)
    {
        task.display();
    }


    // --------------------------------------------------------
    // DISPLAY MOVED-FROM TASKS
    // --------------------------------------------------------

    std::cout << "\nPending tasks after transfer:\n";

    for (const auto& task : pending_tasks)
    {
        task.display();
    }


    // --------------------------------------------------------
    // VERIFY CLASS INVARIANTS
    // --------------------------------------------------------

    std::cout
        << "Source task invariants preserved: "
        << std::ranges::all_of(
               pending_tasks,
               [](const GraphTask& task)
               {
                   return task.invariant();
               }
           )
        << '\n';


    std::cout
        << "Destination task invariants preserved: "
        << std::ranges::all_of(
               worker_tasks,
               [](const GraphTask& task)
               {
                   return task.invariant();
               }
           )
        << '\n';


    // --------------------------------------------------------
    // COMPLETION
    // --------------------------------------------------------

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}