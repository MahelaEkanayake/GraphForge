#include <iostream>
#include <set>
#include <unordered_set>
#include <chrono>
#include <cstdint>
#include <cstddef>

int main()
{
    constexpr std::uint32_t element_count = 500000;
    constexpr std::uint32_t lookup_count = 1000000;

    std::set<std::uint32_t> ordered_set;

    std::unordered_set<std::uint32_t> unordered_set;

    std::cout << "=== Populate Containers ===\n";

    for (std::uint32_t i = 0; i < element_count; ++i)
    {
        ordered_set.insert(i);
        unordered_set.insert(i);
    }

    std::cout << "Elements inserted: "
              << element_count << '\n';


    // --------------------------------------------------------
    // Ordered Set Lookup
    // --------------------------------------------------------

    volatile std::size_t ordered_hits = 0;

    const auto ordered_start =
        std::chrono::steady_clock::now();

    for (std::uint32_t i = 0; i < lookup_count; ++i)
    {
        const auto key = i % element_count;

        ordered_hits = ordered_hits + ordered_set.contains(key);
    }

    const auto ordered_end =
        std::chrono::steady_clock::now();


    // --------------------------------------------------------
    // Unordered Set Lookup
    // --------------------------------------------------------

    volatile std::size_t unordered_hits = 0;

    const auto unordered_start =
        std::chrono::steady_clock::now();

    for (std::uint32_t i = 0; i < lookup_count; ++i)
    {
        const auto key = i % element_count;

        unordered_hits = unordered_hits + unordered_set.contains(key);
    }

    const auto unordered_end =
        std::chrono::steady_clock::now();


    // --------------------------------------------------------
    // Report
    // --------------------------------------------------------

    const auto ordered_time =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            ordered_end - ordered_start
        ).count();

    const auto unordered_time =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            unordered_end - unordered_start
        ).count();

    std::cout << "\n=== Lookup Benchmark ===\n";

    std::cout << "Lookup operations: "
              << lookup_count << '\n';

    std::cout << "Ordered set hits: "
              << ordered_hits << '\n';

    std::cout << "Unordered set hits: "
              << unordered_hits << '\n';

    std::cout << "std::set lookup time: "
              << ordered_time << " ms\n";

    std::cout << "std::unordered_set lookup time: "
              << unordered_time << " ms\n";

    return 0;
}