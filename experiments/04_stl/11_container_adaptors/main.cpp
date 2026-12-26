#include <iostream>
#include <stack>
#include <queue>
#include <vector>
#include <list>
#include <functional>
#include <cstdint>

// ============================================================
// Task Structure
// ============================================================

struct Task
{
    int id;
    int priority;
};

// ============================================================
// Task Comparator
// ============================================================

struct TaskCompare
{
    bool operator()(const Task& a, const Task& b) const
    {
        return a.priority < b.priority;
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. STACK
    // --------------------------------------------------------

    std::cout << "=== STACK ===\n";

    std::stack<int> stack;

    stack.push(10);
    stack.push(20);
    stack.push(30);

    stack.emplace(40);

    std::cout << "Stack size: "
              << stack.size() << '\n';

    std::cout << "Top element: "
              << stack.top() << '\n';

    std::cout << "\nStack processing order:\n";

    while (!stack.empty())
    {
        std::cout << stack.top() << '\n';

        stack.pop();
    }


    // --------------------------------------------------------
    // 2. QUEUE
    // --------------------------------------------------------

    std::cout << "\n=== QUEUE ===\n";

    std::queue<int> queue;

    queue.push(10);
    queue.push(20);
    queue.push(30);

    queue.emplace(40);

    std::cout << "Queue size: "
              << queue.size() << '\n';

    std::cout << "Front element: "
              << queue.front() << '\n';

    std::cout << "Back element: "
              << queue.back() << '\n';

    std::cout << "\nQueue processing order:\n";

    while (!queue.empty())
    {
        std::cout << queue.front() << '\n';

        queue.pop();
    }


    // --------------------------------------------------------
    // 3. PRIORITY QUEUE - MAX HEAP
    // --------------------------------------------------------

    std::cout << "\n=== PRIORITY QUEUE: MAX HEAP ===\n";

    std::priority_queue<int> max_heap;

    max_heap.push(10);
    max_heap.push(50);
    max_heap.push(20);
    max_heap.push(40);
    max_heap.push(30);

    std::cout << "Top element: "
              << max_heap.top() << '\n';

    std::cout << "\nProcessing order:\n";

    while (!max_heap.empty())
    {
        std::cout << max_heap.top() << '\n';

        max_heap.pop();
    }


    // --------------------------------------------------------
    // 4. PRIORITY QUEUE - MIN HEAP
    // --------------------------------------------------------

    std::cout << "\n=== PRIORITY QUEUE: MIN HEAP ===\n";

    std::priority_queue<
        int,
        std::vector<int>,
        std::greater<int>
    > min_heap;

    min_heap.push(10);
    min_heap.push(50);
    min_heap.push(20);
    min_heap.push(40);
    min_heap.push(30);

    std::cout << "Top element: "
              << min_heap.top() << '\n';

    std::cout << "\nProcessing order:\n";

    while (!min_heap.empty())
    {
        std::cout << min_heap.top() << '\n';

        min_heap.pop();
    }


    // --------------------------------------------------------
    // 5. CUSTOM PRIORITY QUEUE
    // --------------------------------------------------------

    std::cout << "\n=== CUSTOM TASK PRIORITY QUEUE ===\n";

    std::priority_queue<
        Task,
        std::vector<Task>,
        TaskCompare
    > task_queue;

    task_queue.push({101, 2});
    task_queue.push({102, 5});
    task_queue.push({103, 1});
    task_queue.push({104, 4});

    std::cout << "\nTask processing order:\n";

    while (!task_queue.empty())
    {
        const Task& task = task_queue.top();

        std::cout << "Task ID: " << task.id
                  << ", Priority: " << task.priority
                  << '\n';

        task_queue.pop();
    }


    // --------------------------------------------------------
    // 6. STACK WITH CUSTOM UNDERLYING CONTAINER
    // --------------------------------------------------------

    std::cout << "\n=== STACK WITH VECTOR ===\n";

    std::stack<int, std::vector<int>> vector_stack;

    vector_stack.push(100);
    vector_stack.push(200);

    std::cout << "Top: "
              << vector_stack.top() << '\n';

    vector_stack.pop();

    std::cout << "Top after pop: "
              << vector_stack.top() << '\n';


    // --------------------------------------------------------
    // 7. QUEUE WITH CUSTOM UNDERLYING CONTAINER
    // --------------------------------------------------------

    std::cout << "\n=== QUEUE WITH LIST ===\n";

    std::queue<int, std::list<int>> list_queue;

    list_queue.push(100);
    list_queue.push(200);
    list_queue.push(300);

    std::cout << "Front: "
              << list_queue.front() << '\n';

    std::cout << "Back: "
              << list_queue.back() << '\n';


    // --------------------------------------------------------
    // 8. GRAPH APPLICATION: DFS STACK
    // --------------------------------------------------------

    std::cout << "\n=== GRAPH APPLICATION: DFS STACK ===\n";

    std::stack<std::uint32_t> dfs_stack;

    dfs_stack.push(0);

    std::cout << "Starting vertex: "
              << dfs_stack.top() << '\n';

    dfs_stack.pop();

    // A complete DFS also needs graph adjacency
    // and a visited-vertex structure.


    // --------------------------------------------------------
    // 9. GRAPH APPLICATION: BFS QUEUE
    // --------------------------------------------------------

    std::cout << "\n=== GRAPH APPLICATION: BFS QUEUE ===\n";

    std::queue<std::uint32_t> bfs_queue;

    bfs_queue.push(0);

    std::cout << "Starting vertex: "
              << bfs_queue.front() << '\n';

    bfs_queue.pop();

    // A complete BFS also needs graph adjacency
    // and a visited-vertex structure.


    // --------------------------------------------------------
    // 10. PROGRAM FINISHED
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}