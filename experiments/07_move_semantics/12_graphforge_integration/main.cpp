#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <iterator>
#include <algorithm>
#include <ranges>
#include <type_traits>
#include <concepts>
#include <fstream>
#include <stdexcept>
#include <cstddef>


// ============================================================
// 1. MOVE-ONLY GRAPH TASK
// ============================================================

class GraphTask
{
private:

    int id_{0};

    std::string operation_;

    std::vector<int> payload_;


public:

    // --------------------------------------------------------
    // FORWARDING CONSTRUCTOR
    // --------------------------------------------------------

    template <typename Name, typename... Values>
    requires std::constructible_from<std::string, Name&&>
          && (std::convertible_to<Values&&, int> && ...)
    explicit GraphTask(
        int id,
        Name&& operation,
        Values&&... values
    )
        : id_(id),
          operation_(std::forward<Name>(operation)),
          payload_{
              static_cast<int>(
                  std::forward<Values>(values)
              )...
          }
    {
        if (id_ <= 0 || operation_.empty())
        {
            throw std::invalid_argument(
                "Invalid GraphTask configuration"
            );
        }
    }


    // --------------------------------------------------------
    // COPY OPERATIONS DISABLED
    // --------------------------------------------------------

    GraphTask(const GraphTask&) = delete;

    GraphTask& operator=(const GraphTask&) = delete;


    // --------------------------------------------------------
    // MOVE CONSTRUCTOR
    // --------------------------------------------------------

    GraphTask(GraphTask&& other) noexcept
        : id_(std::exchange(other.id_, 0)),
          operation_(std::move(other.operation_)),
          payload_(std::move(other.payload_))
    {
        other.operation_.clear();

        other.payload_.clear();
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

            payload_ = std::move(other.payload_);

            other.operation_.clear();

            other.payload_.clear();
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


    std::size_t payload_size() const noexcept
    {
        return payload_.size();
    }


    const std::vector<int>& payload() const noexcept
    {
        return payload_;
    }


    bool empty() const noexcept
    {
        return id_ == 0;
    }


    // --------------------------------------------------------
    // CLASS INVARIANT
    // --------------------------------------------------------

    bool invariant() const noexcept
    {
        if (id_ == 0)
        {
            return operation_.empty() && payload_.empty();
        }

        return !operation_.empty();
    }


    // --------------------------------------------------------
    // DISPLAY
    // --------------------------------------------------------

    void display() const
    {
        std::cout << "Task ID: " << id_;

        if (empty())
        {
            std::cout
                << " | Operation: <moved-from>"
                << " | Payload: <empty>\n";

            return;
        }

        std::cout
            << " | Operation: " << operation_
            << " | Payload: ";

        for (const auto& value : payload_)
        {
            std::cout << value << ' ';
        }

        std::cout << '\n';
    }
};


// ============================================================
// 2. GENERIC TASK FACTORY
// ============================================================

template <typename Name, typename... Values>
requires std::constructible_from<std::string, Name&&>
      && (std::convertible_to<Values&&, int> && ...)
GraphTask make_task(
    int id,
    Name&& operation,
    Values&&... values
)
{
    return GraphTask(
        id,
        std::forward<Name>(operation),
        std::forward<Values>(values)...
    );
}


// ============================================================
// 3. TASK QUEUE
// ============================================================

class TaskQueue
{
private:

    std::vector<GraphTask> tasks_;


public:

    // --------------------------------------------------------
    // PERFECT-FORWARDING ENQUEUE
    // --------------------------------------------------------

    template <typename Name, typename... Values>
    void enqueue(
        int id,
        Name&& operation,
        Values&&... values
    )
    {
        tasks_.emplace_back(
            id,
            std::forward<Name>(operation),
            std::forward<Values>(values)...
        );
    }


    // --------------------------------------------------------
    // TRANSFER TASKS TO ANOTHER QUEUE
    // --------------------------------------------------------

    void transfer_to(TaskQueue& destination)
    {
        if (this == &destination)
        {
            return;
        }

        destination.tasks_.reserve(
            destination.tasks_.size() + tasks_.size()
        );

        destination.tasks_.insert(
            destination.tasks_.end(),

            std::make_move_iterator(tasks_.begin()),

            std::make_move_iterator(tasks_.end())
        );

        tasks_.clear();
    }


    // --------------------------------------------------------
    // ACCESSORS
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return tasks_.size();
    }


    bool empty() const noexcept
    {
        return tasks_.empty();
    }


    const std::vector<GraphTask>& tasks() const noexcept
    {
        return tasks_;
    }


    // --------------------------------------------------------
    // INVARIANT VALIDATION
    // --------------------------------------------------------

    bool invariants_preserved() const
    {
        return std::ranges::all_of(
            tasks_,
            [](const GraphTask& task)
            {
                return task.invariant();
            }
        );
    }


    // --------------------------------------------------------
    // DISPLAY
    // --------------------------------------------------------

    void display() const
    {
        for (const auto& task : tasks_)
        {
            task.display();
        }
    }
};


// ============================================================
// 4. GRAPH SNAPSHOT
// ============================================================

struct GraphSnapshot
{
    std::size_t task_count{0};

    std::size_t payload_value_count{0};

    std::vector<int> task_ids;
};


// ============================================================
// 5. SNAPSHOT FACTORY
// ============================================================

GraphSnapshot make_snapshot(const TaskQueue& queue)
{
    GraphSnapshot snapshot;

    snapshot.task_count = queue.size();

    snapshot.task_ids.reserve(queue.size());

    for (const auto& task : queue.tasks())
    {
        snapshot.task_ids.push_back(task.id());

        snapshot.payload_value_count +=
            task.payload_size();
    }

    return snapshot;
}


// ============================================================
// 6. RAII AUDIT LOG
// ============================================================

void write_audit_log(
    const GraphSnapshot& snapshot,
    const std::string& path
)
{
    // std::ofstream automatically closes its file
    // when the object leaves its scope.

    std::ofstream log(path);

    if (!log)
    {
        throw std::runtime_error(
            "Unable to create GraphForge audit log"
        );
    }


    log << "GraphForge Stage 07 Snapshot\n";

    log << "Tasks: "
        << snapshot.task_count
        << '\n';

    log << "Payload values: "
        << snapshot.payload_value_count
        << '\n';

    log << "Task IDs: ";

    for (const auto id : snapshot.task_ids)
    {
        log << id << ' ';
    }

    log << '\n';
}


// ============================================================
// 7. COMPILE-TIME VALIDATION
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


    try
    {
        // ----------------------------------------------------
        // TEST 1: TASK FACTORY AND MOVE CONSTRUCTION
        // ----------------------------------------------------

        std::cout
            << "=== TASK FACTORY AND MOVE CONSTRUCTION ===\n";


        GraphTask factory_source = make_task(
            100,
            "subgraph-analysis",
            5,
            10,
            15
        );


        GraphTask factory_destination(
            std::move(factory_source)
        );


        std::cout << "Destination task:\n";

        factory_destination.display();


        std::cout << "Moved-from source:\n";

        factory_source.display();


        std::cout
            << "Source invariant: "
            << factory_source.invariant()
            << '\n';


        std::cout
            << "Destination invariant: "
            << factory_destination.invariant()
            << '\n';


        // ----------------------------------------------------
        // TEST 2: MOVE ASSIGNMENT
        // ----------------------------------------------------

        std::cout
            << "\n=== MOVE ASSIGNMENT ===\n";


        GraphTask assignment_source(
            101,
            "partition-analysis",
            10,
            20,
            30
        );


        GraphTask assignment_destination(
            102,
            "temporary-task",
            99
        );


        assignment_destination = std::move(assignment_source);


        std::cout << "Assignment destination:\n";

        assignment_destination.display();


        std::cout << "Assignment source:\n";

        assignment_source.display();


        std::cout
            << "Assignment source invariant: "
            << assignment_source.invariant()
            << '\n';


        std::cout
            << "Assignment destination invariant: "
            << assignment_destination.invariant()
            << '\n';


        // ----------------------------------------------------
        // TEST 3: SELF-MOVE ASSIGNMENT
        // ----------------------------------------------------

        std::cout
            << "\n=== SELF-MOVE ASSIGNMENT ===\n";


        GraphTask* self_alias = &assignment_destination;

        assignment_destination = std::move(*self_alias);


        assignment_destination.display();


        std::cout
            << "Invariant after self-move: "
            << assignment_destination.invariant()
            << '\n';


        // ----------------------------------------------------
        // TEST 4: CREATE PENDING TASKS
        // ----------------------------------------------------

        std::cout
            << "\n=== PENDING TASK QUEUE ===\n";


        TaskQueue pending_queue;


        std::string operation_name =
            "degree-analysis";


        pending_queue.enqueue(
            1,
            operation_name,
            10,
            20,
            30
        );


        pending_queue.enqueue(
            2,
            std::string("centrality-analysis"),
            15,
            25,
            35
        );


        pending_queue.enqueue(
            3,
            "graph-partitioning",
            20,
            40,
            60
        );


        std::cout
            << "Original operation name: "
            << operation_name
            << '\n';


        std::cout << "\nPending tasks:\n";

        pending_queue.display();


        std::cout
            << "Pending queue size: "
            << pending_queue.size()
            << '\n';


        // ----------------------------------------------------
        // TEST 5: MOVE TASKS INTO WORKER QUEUE
        // ----------------------------------------------------

        std::cout
            << "\n=== WORKER QUEUE TRANSFER ===\n";


        TaskQueue worker_queue;


        pending_queue.transfer_to(worker_queue);


        std::cout << "Worker tasks:\n";

        worker_queue.display();


        std::cout
            << "Pending queue size after transfer: "
            << pending_queue.size()
            << '\n';


        std::cout
            << "Worker queue size after transfer: "
            << worker_queue.size()
            << '\n';


        std::cout
            << "Pending queue invariants: "
            << pending_queue.invariants_preserved()
            << '\n';


        std::cout
            << "Worker queue invariants: "
            << worker_queue.invariants_preserved()
            << '\n';


        // ----------------------------------------------------
        // TEST 6: SNAPSHOT CREATION
        // ----------------------------------------------------

        std::cout
            << "\n=== GRAPH SNAPSHOT ===\n";


        GraphSnapshot snapshot =
            make_snapshot(worker_queue);


        std::cout
            << "Snapshot task count: "
            << snapshot.task_count
            << '\n';


        std::cout
            << "Snapshot payload values: "
            << snapshot.payload_value_count
            << '\n';


        std::cout << "Snapshot task IDs: ";

        for (const auto id : snapshot.task_ids)
        {
            std::cout << id << ' ';
        }

        std::cout << '\n';


        // ----------------------------------------------------
        // TEST 7: RAII AUDIT LOG
        // ----------------------------------------------------

        std::cout
            << "\n=== RAII AUDIT LOG ===\n";


        const std::string log_path =
            "build/graphforge_audit.log";


        write_audit_log(snapshot, log_path);


        std::ifstream audit_file(log_path);


        std::cout
            << "Audit log created: "
            << audit_file.is_open()
            << '\n';


        std::cout << "Audit log contents:\n";


        std::string line;

        while (std::getline(audit_file, line))
        {
            std::cout << line << '\n';
        }


        // ----------------------------------------------------
        // TEST 8: FINAL VALIDATION
        // ----------------------------------------------------

        std::cout
            << "\n=== FINAL VALIDATION ===\n";


        std::cout
            << "Factory destination invariant: "
            << factory_destination.invariant()
            << '\n';


        std::cout
            << "Move assignment destination invariant: "
            << assignment_destination.invariant()
            << '\n';


        std::cout
            << "Pending queue is empty: "
            << pending_queue.empty()
            << '\n';


        std::cout
            << "Worker queue invariants preserved: "
            << worker_queue.invariants_preserved()
            << '\n';


        std::cout
            << "\n=== PROGRAM FINISHED ===\n";
    }
    catch (const std::exception& error)
    {
        std::cerr
            << "GraphForge error: "
            << error.what()
            << '\n';

        return 1;
    }


    return 0;
}