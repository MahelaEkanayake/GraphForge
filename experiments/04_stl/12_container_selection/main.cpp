#include <iostream>
#include <vector>
#include <deque>
#include <list>
#include <set>
#include <unordered_set>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstddef>
#include <string>

// ============================================================
// Configuration
// ============================================================

constexpr std::uint32_t ELEMENT_COUNT = 200000;
constexpr std::uint32_t QUERY_COUNT = 250000;
constexpr int REPETITIONS = 5;


// ============================================================
// Benchmark Utility
// ============================================================

template <typename Function>
void benchmark(
    const std::string& label,
    Function&& function
)
{
    std::vector<double> timings;

    std::uint64_t checksum = 0;

    // Warm-up
    function();

    for (int repetition = 0;
         repetition < REPETITIONS;
         ++repetition)
    {
        const auto start = std::chrono::steady_clock::now();

        const std::uint64_t result = function();

        const auto finish = std::chrono::steady_clock::now();

        const double elapsed =
            std::chrono::duration<double, std::milli>(
                finish - start
            ).count();

        timings.push_back(elapsed);

        checksum += result;
    }

    std::sort(timings.begin(), timings.end());

    const double median =
        timings[timings.size() / 2];

    std::cout << label
              << ": " << median << " ms"
              << " | Checksum: " << checksum
              << '\n';
}


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "========================================\n";
    std::cout << " GRAPHFORGE CONTAINER PERFORMANCE STUDY\n";
    std::cout << "========================================\n";

    std::cout << "Element count: "
              << ELEMENT_COUNT << '\n';

    std::cout << "Query count: "
              << QUERY_COUNT << '\n';

    std::cout << "Benchmark repetitions: "
              << REPETITIONS << '\n';


    // ========================================================
    // A. CONTAINER CONSTRUCTION
    // ========================================================

    std::cout << "\n=== CONTAINER CONSTRUCTION ===\n";

    std::vector<std::uint32_t> vector_data;

    vector_data.reserve(ELEMENT_COUNT);

    std::deque<std::uint32_t> deque_data;

    std::list<std::uint32_t> list_data;

    std::set<std::uint32_t> ordered_set;

    std::unordered_set<std::uint32_t> unordered_set;

    unordered_set.max_load_factor(0.7f);

    unordered_set.reserve(ELEMENT_COUNT);

    for (std::uint32_t i = 0; i < ELEMENT_COUNT; ++i)
    {
        vector_data.push_back(i);

        deque_data.push_back(i);

        list_data.push_back(i);

        ordered_set.insert(i);

        unordered_set.insert(i);
    }

    std::cout << "All containers populated.\n";


    // ========================================================
    // B. VECTOR CAPACITY
    // ========================================================

    std::cout << "\n=== VECTOR MEMORY INFORMATION ===\n";

    std::cout << "Vector size: "
              << vector_data.size() << '\n';

    std::cout << "Vector capacity: "
              << vector_data.capacity() << '\n';

    std::cout << "Size of vector object: "
              << sizeof(vector_data) << " bytes\n";

    std::cout << "Element storage estimate: "
              << vector_data.capacity() *
                 sizeof(std::uint32_t)
              << " bytes\n";

    std::cout << "Size of list object: "
              << sizeof(list_data) << " bytes\n";

    std::cout << "Size of deque object: "
              << sizeof(deque_data) << " bytes\n";

    std::cout << "Note: Container object sizes do not include "
              << "their dynamically allocated element storage.\n";

    std::cout << "Exact memory usage of list, deque and "
              << "associative containers is implementation-dependent.\n";


    // ========================================================
    // C. SEQUENTIAL TRAVERSAL
    // ========================================================

    std::cout << "\n=== SEQUENTIAL TRAVERSAL ===\n";

    benchmark(
        "Vector traversal",
        [&]() -> std::uint64_t
        {
            std::uint64_t sum = 0;

            for (const auto value : vector_data)
            {
                sum += value;
            }

            return sum;
        }
    );


    benchmark(
        "Deque traversal",
        [&]() -> std::uint64_t
        {
            std::uint64_t sum = 0;

            for (const auto value : deque_data)
            {
                sum += value;
            }

            return sum;
        }
    );


    benchmark(
        "List traversal",
        [&]() -> std::uint64_t
        {
            std::uint64_t sum = 0;

            for (const auto value : list_data)
            {
                sum += value;
            }

            return sum;
        }
    );


    // ========================================================
    // D. GENERATE SEARCH QUERIES
    // ========================================================

    std::cout << "\n=== GENERATE SEARCH QUERIES ===\n";

    std::vector<std::uint32_t> queries;

    queries.reserve(QUERY_COUNT);

    for (std::uint32_t i = 0; i < QUERY_COUNT; ++i)
    {
        if (i % 4 == 0)
        {
            // Existing element
            queries.push_back(i % ELEMENT_COUNT);
        }
        else
        {
            // Non-existing element
            queries.push_back(
                ELEMENT_COUNT + (i % ELEMENT_COUNT)
            );
        }
    }

    std::cout << "Search queries generated.\n";

    std::cout << "Expected successful lookups: "
              << QUERY_COUNT / 4 << '\n';


    // ========================================================
    // E. EXACT MEMBERSHIP LOOKUP
    // ========================================================

    std::cout << "\n=== EXACT MEMBERSHIP LOOKUP ===\n";


    benchmark(
        "Sorted vector + binary_search",
        [&]() -> std::uint64_t
        {
            std::uint64_t hits = 0;

            for (const auto key : queries)
            {
                hits += std::binary_search(
                    vector_data.begin(),
                    vector_data.end(),
                    key
                );
            }

            return hits;
        }
    );


    benchmark(
        "std::set + contains",
        [&]() -> std::uint64_t
        {
            std::uint64_t hits = 0;

            for (const auto key : queries)
            {
                hits += ordered_set.contains(key);
            }

            return hits;
        }
    );


    benchmark(
        "std::unordered_set + contains",
        [&]() -> std::uint64_t
        {
            std::uint64_t hits = 0;

            for (const auto key : queries)
            {
                hits += unordered_set.contains(key);
            }

            return hits;
        }
    );


    // ========================================================
    // F. FINAL CONTAINER INFORMATION
    // ========================================================

    std::cout << "\n=== FINAL CONTAINER INFORMATION ===\n";

    std::cout << "Vector size: "
              << vector_data.size() << '\n';

    std::cout << "Deque size: "
              << deque_data.size() << '\n';

    std::cout << "List size: "
              << list_data.size() << '\n';

    std::cout << "Set size: "
              << ordered_set.size() << '\n';

    std::cout << "Unordered set size: "
              << unordered_set.size() << '\n';

    std::cout << "Unordered set bucket count: "
              << unordered_set.bucket_count() << '\n';

    std::cout << "Unordered set load factor: "
              << unordered_set.load_factor() << '\n';


    // ========================================================
    // G. FINISHED
    // ========================================================

    std::cout << "\n========================================\n";
    std::cout << " BENCHMARK COMPLETED\n";
    std::cout << "========================================\n";

    return 0;
}