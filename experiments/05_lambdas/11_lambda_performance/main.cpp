#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

// =============================================================
// BENCHMARK CONFIGURATION
// =============================================================

constexpr std::size_t ITERATIONS = 5'000'000;
constexpr int REPETITIONS = 5;

// The volatile write makes the final checksum observable,
// discouraging the compiler from eliminating the benchmark work.
volatile std::uint64_t benchmark_sink = 0;

// =============================================================
// ORDINARY FUNCTION FOR FUNCTION-POINTER BENCHMARK
// =============================================================

std::uint32_t triple_plus_one(std::uint32_t value)
{
    return value * 3u + 1u;
}

// =============================================================
// BENCHMARK RESULT
// =============================================================

struct BenchmarkResult
{
    double median_ms;
    std::uint64_t checksum;
};

// =============================================================
// GENERIC BENCHMARK FUNCTION
// =============================================================

template <typename Callable>
BenchmarkResult benchmark(
    const char* name,
    Callable&& callable,
    std::uint32_t seed)
{
    using Clock = std::chrono::steady_clock;

    std::array<double, REPETITIONS> measurements{};

    std::uint64_t final_checksum = 0;

    for (int repetition = 0;
         repetition < REPETITIONS;
         ++repetition)
    {
        std::uint32_t state = seed;
        std::uint64_t checksum = 0;

        const auto start = Clock::now();

        for (std::size_t i = 0; i < ITERATIONS; ++i)
        {
            // Each iteration depends on the previous result.
            state = callable(state);

            checksum += state;
        }

        const auto end = Clock::now();

        // Make the result observable outside the benchmark.
        benchmark_sink = checksum;

        const std::chrono::duration<double, std::milli>
            elapsed = end - start;

        measurements[repetition] = elapsed.count();

        final_checksum = checksum;
    }

    std::sort(
        measurements.begin(),
        measurements.end()
    );

    const double median = measurements[REPETITIONS / 2];

    std::cout << name
              << " | Median: "
              << median
              << " ms | Checksum: "
              << final_checksum << '\n';

    return {median, final_checksum};
}


// =============================================================
// GRAPH NODE
// =============================================================

struct Node
{
    int id;
    int degree;
    double weight;
};


int main()
{
    // =========================================================
    // EXPERIMENT 1: CLOSURE OBJECT SIZES
    // =========================================================

    std::cout << "\n=== CLOSURE OBJECT SIZES ===\n";

    auto no_capture = []()
    {
        return 10;
    };

    int threshold = 10;

    auto value_capture = [threshold]()
    {
        return threshold;
    };

    auto reference_capture = [&threshold]()
    {
        return threshold;
    };

    std::cout << "No capture: "
              << sizeof(no_capture) << " bytes\n";

    std::cout << "Value capture: "
              << sizeof(value_capture) << " bytes\n";

    std::cout << "Reference capture: "
              << sizeof(reference_capture) << " bytes\n";


    // =========================================================
    // EXPERIMENT 2: LARGE VECTOR CAPTURE
    // =========================================================

    std::cout << "\n=== LARGE VECTOR CAPTURE ===\n";

    std::vector<int> large_data(1'000'000, 1);

    auto vector_by_value = [copy = large_data]()
    {
        return copy.size();
    };

    auto vector_by_reference = [&large_data]()
    {
        return large_data.size();
    };

    std::cout << "Original vector elements: "
              << large_data.size() << '\n';

    std::cout << "Copied vector elements: "
              << vector_by_value() << '\n';

    std::cout << "Referenced vector elements: "
              << vector_by_reference() << '\n';

    std::cout << "Value-capturing closure size: "
              << sizeof(vector_by_value) << " bytes\n";

    std::cout << "Reference-capturing closure size: "
              << sizeof(vector_by_reference) << " bytes\n";

    std::cout << "Note: Closure size does not include "
              << "the vector's allocated element buffer.\n";


    // =========================================================
    // EXPERIMENT 3: MOVE CAPTURE
    // =========================================================

    std::cout << "\n=== MOVE CAPTURE ===\n";

    std::vector<int> movable_data(1'000'000, 2);

    auto move_capture = [data = std::move(movable_data)]()
    {
        return data.size();
    };

    std::cout << "Elements owned by lambda: "
              << move_capture() << '\n';

    std::cout << "Size of move-capturing closure: "
              << sizeof(move_capture) << " bytes\n";


    // =========================================================
    // EXPERIMENT 4: TYPE ERASURE STORAGE
    // =========================================================

    std::cout << "\n=== STD::FUNCTION STORAGE ===\n";

    auto small_lambda = [](int value)
    {
        return value * 2;
    };

    std::function<int(int)> wrapped_lambda = small_lambda;

    std::cout << "Direct lambda object size: "
              << sizeof(small_lambda) << " bytes\n";

    std::cout << "std::function object size: "
              << sizeof(wrapped_lambda) << " bytes\n";

    std::cout << "Direct result: "
              << small_lambda(10) << '\n';

    std::cout << "Wrapped result: "
              << wrapped_lambda(10) << '\n';


    // =========================================================
    // EXPERIMENT 5: TEMPLATE-BASED CALLABLE
    // =========================================================

    std::cout << "\n=== TEMPLATE-BASED CALLABLE ===\n";

    auto direct_lambda = [](int value)
    {
        return value * 3 + 1;
    };

    auto execute = [](auto&& operation, int value)
    {
        return operation(value);
    };

    std::cout << "Template-style execution: "
              << execute(direct_lambda, 10) << '\n';


    // =========================================================
    // EXPERIMENT 6: CORRECTED PERFORMANCE BENCHMARK
    // =========================================================

    std::cout << "\n=== CALLABLE PERFORMANCE BENCHMARK ===\n";

    std::cout << "Iterations per repetition: "
            << ITERATIONS << '\n';

    std::cout << "Repetitions: "
            << REPETITIONS << '\n';

    // Generate a runtime seed.
    const auto seed = static_cast<std::uint32_t>(
        std::chrono::steady_clock::now()
            .time_since_epoch()
            .count()
    );

    // Direct lambda.
    auto benchmark_lambda = [](std::uint32_t value)
    {
        return value * 3u + 1u;
    };

    // Function pointer.
    std::uint32_t (*function_pointer)(std::uint32_t)
        = triple_plus_one;

    // Type-erased callable.
    std::function<std::uint32_t(std::uint32_t)> function_wrapper =
        benchmark_lambda;

    // Run all three using the same starting value.
    const auto direct_result = benchmark(
        "Direct lambda",
        benchmark_lambda,
        seed
    );

    const auto pointer_result = benchmark(
        "Function pointer",
        function_pointer,
        seed
    );

    const auto wrapper_result = benchmark(
        "std::function",
        function_wrapper,
        seed
    );

    const bool checksums_match =
        direct_result.checksum == pointer_result.checksum &&
        pointer_result.checksum == wrapper_result.checksum;

    std::cout << "All checksums match: "
            << std::boolalpha
            << checksums_match << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}