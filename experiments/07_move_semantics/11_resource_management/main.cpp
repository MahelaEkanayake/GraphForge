#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <utility>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <type_traits>


// ============================================================
// 1. TRACKED RESOURCE
// ============================================================

class TrackedResource
{
private:

    std::string name_;


public:

    explicit TrackedResource(std::string name)
        : name_(std::move(name))
    {
        std::cout
            << "Acquired resource: "
            << name_
            << '\n';
    }


    ~TrackedResource()
    {
        std::cout
            << "Released resource: "
            << name_
            << '\n';
    }


    void use() const
    {
        std::cout
            << "Using resource: "
            << name_
            << '\n';
    }
};


// ============================================================
// 2. CUSTOM DELETER
// ============================================================

struct LoggingDeleter
{
    void operator()(int* pointer) const noexcept
    {
        std::cout
            << "Custom deleter released resource\n";

        delete pointer;
    }
};


// ============================================================
// 3. GRAPH NODE WITH NON-OWNING BACKWARD LINK
// ============================================================

struct GraphNode
{
    std::string name;

    std::shared_ptr<GraphNode> next;

    std::weak_ptr<GraphNode> previous;


    explicit GraphNode(std::string node_name)
        : name(std::move(node_name))
    {
    }
};


// ============================================================
// 4. RAII FILE HANDLE
// ============================================================

class FileHandle
{
private:

    std::string path_;

    std::FILE* file_;


public:

    // --------------------------------------------------------
    // CONSTRUCTOR
    // --------------------------------------------------------

    explicit FileHandle(
        const std::string& path,
        const char* mode
    )
        : path_(path),
          file_(std::fopen(path_.c_str(), mode))
    {
        if (file_ == nullptr)
        {
            throw std::runtime_error(
                "Failed to open file: " + path_
            );
        }
    }


    // --------------------------------------------------------
    // DESTRUCTOR
    // --------------------------------------------------------

    ~FileHandle()
    {
        close();
    }


    // --------------------------------------------------------
    // COPY OPERATIONS DISABLED
    // --------------------------------------------------------

    FileHandle(const FileHandle&) = delete;

    FileHandle& operator=(const FileHandle&) = delete;


    // --------------------------------------------------------
    // MOVE CONSTRUCTOR
    // --------------------------------------------------------

    FileHandle(FileHandle&& other) noexcept
        : path_(std::move(other.path_)),
          file_(std::exchange(other.file_, nullptr))
    {
        other.path_.clear();
    }


    // --------------------------------------------------------
    // MOVE ASSIGNMENT
    // --------------------------------------------------------

    FileHandle& operator=(FileHandle&& other) noexcept
    {
        if (this != &other)
        {
            close();

            path_ = std::move(other.path_);

            file_ = std::exchange(other.file_, nullptr);

            other.path_.clear();
        }

        return *this;
    }


    // --------------------------------------------------------
    // WRITE OPERATION
    // --------------------------------------------------------

    bool write_line(const std::string& text)
    {
        if (file_ == nullptr)
        {
            return false;
        }

        return std::fprintf(
            file_,
            "%s\n",
            text.c_str()
        ) >= 0;
    }


    // --------------------------------------------------------
    // RESOURCE STATE
    // --------------------------------------------------------

    bool is_open() const noexcept
    {
        return file_ != nullptr;
    }


    // --------------------------------------------------------
    // RESOURCE RELEASE
    // --------------------------------------------------------

    void close() noexcept
    {
        if (file_ != nullptr)
        {
            std::fclose(file_);

            file_ = nullptr;
        }
    }
};


// ============================================================
// 5. COMPILE-TIME VALIDATION
// ============================================================

static_assert(!std::is_copy_constructible_v<FileHandle>);

static_assert(!std::is_copy_assignable_v<FileHandle>);

static_assert(std::is_move_constructible_v<FileHandle>);

static_assert(std::is_move_assignable_v<FileHandle>);

static_assert(std::is_nothrow_move_constructible_v<FileHandle>);

static_assert(std::is_nothrow_move_assignable_v<FileHandle>);


// ============================================================
// 6. EXCEPTION-SAFETY DEMONSTRATION
// ============================================================

void demonstrate_exception_cleanup()
{
    auto task_metadata =
        std::make_unique<TrackedResource>(
            "temporary task metadata"
        );

    auto graph_buffer =
        std::make_unique<TrackedResource>(
            "temporary graph buffer"
        );

    task_metadata->use();

    graph_buffer->use();

    std::cout
        << "Simulating a processing exception...\n";

    throw std::runtime_error(
        "simulated processing failure"
    );
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: UNIQUE OWNERSHIP
    // --------------------------------------------------------

    std::cout << "=== UNIQUE OWNERSHIP ===\n";

    {
        auto pending_resource =
            std::make_unique<TrackedResource>(
                "worker buffer"
            );

        pending_resource->use();


        auto worker_resource =
            std::move(pending_resource);


        std::cout
            << "Source owner is nullptr: "
            << (pending_resource == nullptr)
            << '\n';


        worker_resource->use();
    }


    // --------------------------------------------------------
    // TEST 2: UNIQUE POINTER ARRAYS
    // --------------------------------------------------------

    std::cout << "\n=== UNIQUE POINTER ARRAYS ===\n";

    auto counters = std::make_unique<int[]>(3);

    counters[0] = 100;

    counters[1] = 200;

    counters[2] = 300;


    std::cout << "Array values: ";

    for (std::size_t i = 0; i < 3; ++i)
    {
        std::cout << counters[i] << ' ';
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // TEST 3: SHARED OWNERSHIP
    // --------------------------------------------------------

    std::cout << "\n=== SHARED OWNERSHIP ===\n";

    auto graph_metadata =
        std::make_shared<std::string>(
            "GraphForge metadata"
        );


    auto worker_a = graph_metadata;


    std::cout
        << "Shared owner count: "
        << graph_metadata.use_count()
        << '\n';


    worker_a.reset();


    std::cout
        << "After worker reset: "
        << graph_metadata.use_count()
        << '\n';


    // --------------------------------------------------------
    // TEST 4: WEAK POINTER AND GRAPH RELATIONSHIPS
    // --------------------------------------------------------

    std::cout
        << "\n=== WEAK POINTER: GRAPH RELATIONSHIPS ===\n";


    std::weak_ptr<GraphNode> external_observer;


    {
        auto first = std::make_shared<GraphNode>(
            "vertex-A"
        );

        auto second = std::make_shared<GraphNode>(
            "vertex-B"
        );


        // Forward relationship owns the next node.
        first->next = second;

        // Backward relationship does not own the previous node.
        second->previous = first;


        external_observer = first;


        std::cout
            << "Forward edge owner count: "
            << second.use_count()
            << '\n';


        if (auto previous = second->previous.lock())
        {
            std::cout
                << "Backward link observed: "
                << previous->name
                << '\n';
        }
    }


    std::cout
        << "First node expired after scope: "
        << external_observer.expired()
        << '\n';


    // --------------------------------------------------------
    // TEST 5: CUSTOM DELETER
    // --------------------------------------------------------

    std::cout << "\n=== CUSTOM DELETER ===\n";

    {
        std::unique_ptr<int, LoggingDeleter> value(
            new int(42)
        );


        std::cout
            << "Managed value: "
            << *value
            << '\n';
    }


    // --------------------------------------------------------
    // TEST 6: RAII FILE HANDLE
    // --------------------------------------------------------

    std::cout << "\n=== RAII FILE HANDLE ===\n";

    const std::string file_path =
        "build/raii_demo.txt";


    {
        FileHandle output(
            file_path,
            "w"
        );


        std::cout
            << "Original handle is open: "
            << output.is_open()
            << '\n';


        FileHandle destination(
            "build/temporary_old_file.txt",
            "w"
        );


        destination = std::move(output);


        std::cout
            << "Original handle after move: "
            << output.is_open()
            << '\n';


        std::cout
            << "Destination handle after move: "
            << destination.is_open()
            << '\n';


        std::cout
            << "Write operation succeeded: "
            << destination.write_line(
                   "GraphForge resource management"
               )
            << '\n';
    }


    // FileHandle has now left its scope.
    // Its destructor has automatically closed the file.

    std::ifstream input(file_path);

    std::string file_content;


    if (std::getline(input, file_content))
    {
        std::cout
            << "File content after handle destruction: "
            << file_content
            << '\n';
    }


    // --------------------------------------------------------
    // TEST 7: EXCEPTION SAFETY
    // --------------------------------------------------------

    std::cout << "\n=== EXCEPTION SAFETY ===\n";


    try
    {
        demonstrate_exception_cleanup();
    }
    catch (const std::exception& error)
    {
        std::cout
            << "Caught exception: "
            << error.what()
            << '\n';
    }


    // --------------------------------------------------------
    // COMPLETION
    // --------------------------------------------------------

    std::cout
        << "\n=== PROGRAM FINISHED ===\n";


    return 0;
}