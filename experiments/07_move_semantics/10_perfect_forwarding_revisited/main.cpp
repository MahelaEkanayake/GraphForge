#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <type_traits>
#include <concepts>
#include <functional>


// ============================================================
// 1. REFERENCE COLLAPSING VALIDATION
// ============================================================

using LRef = std::string&;
using RRef = std::string&&;

static_assert(std::is_same_v<LRef&, std::string&>);
static_assert(std::is_same_v<LRef&&, std::string&>);
static_assert(std::is_same_v<RRef&, std::string&>);
static_assert(std::is_same_v<RRef&&, std::string&&>);


// ============================================================
// 2. OVERLOADS FOR VALUE CATEGORY DETECTION
// ============================================================

void process(std::string& value)
{
    std::cout
        << "Selected overload: mutable lvalue reference"
        << " | Value: " << value << '\n';
}


void process(const std::string& value)
{
    std::cout
        << "Selected overload: const lvalue reference"
        << " | Value: " << value << '\n';
}


void process(std::string&& value)
{
    std::cout
        << "Selected overload: rvalue reference"
        << " | Value: " << value << '\n';
}


// ============================================================
// 3. FORWARDING REFERENCE INSPECTION
// ============================================================

template <typename T>
void forwarding_probe(T&& value)
{
    using ReferredType = std::remove_reference_t<T>;

    std::cout
        << "T is an lvalue reference: "
        << std::is_lvalue_reference_v<T>
        << '\n';

    std::cout
        << "T refers to a const type: "
        << std::is_const_v<ReferredType>
        << '\n';

    process(std::forward<T>(value));
}


// ============================================================
// 4. PERFECT FORWARDING WRAPPER
// ============================================================

template <typename T>
void forward_to_process(T&& value)
{
    process(std::forward<T>(value));
}


// ============================================================
// 5. UNCONDITIONAL MOVE WRAPPER
// ============================================================

template <typename T>
void move_to_process(T&& value)
{
    process(std::move(value));
}


// ============================================================
// 6. GRAPHFORGE TASK RECORD
//    FORWARDING CONSTRUCTOR
// ============================================================

class TaskRecord
{
private:

    std::string operation_;

    std::vector<int> payload_;


public:

    template <typename Name, typename... Values>
    requires std::constructible_from<std::string, Name&&>
          && (std::convertible_to<Values&&, int> && ...)
    explicit TaskRecord(
        Name&& name,
        Values&&... values
    )
        : operation_(std::forward<Name>(name)),
          payload_{
              static_cast<int>(
                  std::forward<Values>(values)
              )...
          }
    {
    }


    void display() const
    {
        std::cout
            << "Operation: " << operation_
            << " | Payload: ";

        for (const auto& value : payload_)
        {
            std::cout << value << ' ';
        }

        std::cout << '\n';
    }
};


// ============================================================
// 7. GENERIC FACTORY WITH PERFECT FORWARDING
// ============================================================

template <typename Name, typename... Values>
requires std::constructible_from<std::string, Name&&>
      && (std::convertible_to<Values&&, int> && ...)
TaskRecord make_task(
    Name&& name,
    Values&&... values
)
{
    return TaskRecord(
        std::forward<Name>(name),
        std::forward<Values>(values)...
    );
}


// ============================================================
// 8. GENERIC INVOCATION WITH PERFECT FORWARDING
// ============================================================

template <typename Callable, typename... Args>
decltype(auto) invoke_forwarded(
    Callable&& callable,
    Args&&... args
)
{
    return std::invoke(
        std::forward<Callable>(callable),
        std::forward<Args>(args)...
    );
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: REFERENCE COLLAPSING
    // --------------------------------------------------------

    std::cout << "=== REFERENCE COLLAPSING ===\n";

    std::cout
        << "LRef &  -> string&: "
        << std::is_same_v<LRef&, std::string&>
        << '\n';

    std::cout
        << "LRef && -> string&: "
        << std::is_same_v<LRef&&, std::string&>
        << '\n';

    std::cout
        << "RRef &  -> string&: "
        << std::is_same_v<RRef&, std::string&>
        << '\n';

    std::cout
        << "RRef && -> string&&: "
        << std::is_same_v<RRef&&, std::string&&>
        << '\n';


    // --------------------------------------------------------
    // TEST 2: FORWARDING REFERENCE TYPE DEDUCTION
    // --------------------------------------------------------

    std::cout
        << "\n=== FORWARDING REFERENCE DEDUCTION ===\n";

    std::string mutable_name = "GraphForge";

    const std::string const_name = "GraphEngine";


    std::cout << "\nMutable lvalue:\n";

    forwarding_probe(mutable_name);


    std::cout << "\nConst lvalue:\n";

    forwarding_probe(const_name);


    std::cout << "\nRvalue:\n";

    forwarding_probe(std::string("FPGA"));


    // --------------------------------------------------------
    // TEST 3: PERFECT FORWARDING
    // --------------------------------------------------------

    std::cout
        << "\n=== PERFECT FORWARDING ===\n";

    std::string graph_name = "GraphForge";

    const std::string hardware_name = "FPGA";


    std::cout << "\nMutable lvalue:\n";

    forward_to_process(graph_name);


    std::cout << "\nConst lvalue:\n";

    forward_to_process(hardware_name);


    std::cout << "\nRvalue:\n";

    forward_to_process(std::string("Processor"));


    // --------------------------------------------------------
    // TEST 4: STD::MOVE VS STD::FORWARD
    // --------------------------------------------------------

    std::cout
        << "\n=== STD::MOVE VS STD::FORWARD ===\n";

    std::string original = "GraphForge";


    std::cout << "\nUsing perfect forwarding:\n";

    forward_to_process(original);


    std::cout << "\nUsing std::move:\n";

    move_to_process(original);


    std::cout
        << "\nOriginal string after dispatch: "
        << original
        << '\n';


    // --------------------------------------------------------
    // TEST 5: FORWARDING CONSTRUCTOR AND FACTORY
    // --------------------------------------------------------

    std::cout
        << "\n=== FORWARDING CONSTRUCTOR AND FACTORY ===\n";

    std::string operation_name = "degree-analysis";

    int middle_value = 20;


    std::cout << "\nFactory with lvalue arguments:\n";

    TaskRecord degree_task = make_task(
        operation_name,
        10,
        middle_value,
        30
    );

    degree_task.display();


    std::cout
        << "Original operation name: "
        << operation_name
        << '\n';


    std::cout << "\nFactory with rvalue arguments:\n";

    TaskRecord centrality_task = make_task(
        std::string("centrality-analysis"),
        5,
        15
    );

    centrality_task.display();


    // --------------------------------------------------------
    // TEST 6: GENERIC INVOCATION
    // --------------------------------------------------------

    std::cout
        << "\n=== GENERIC INVOCATION ===\n";

    auto describe = [](
        const std::string& category,
        int count
    )
    {
        return category + ": " + std::to_string(count);
    };


    std::string node_label = "Nodes";


    std::cout
        << invoke_forwarded(
               describe,
               node_label,
               150
           )
        << '\n';


    std::cout
        << invoke_forwarded(
               describe,
               std::string("Edges"),
               320
           )
        << '\n';


    // --------------------------------------------------------
    // COMPLETION
    // --------------------------------------------------------

    std::cout
        << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}