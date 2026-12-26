#include <iostream>
#include <vector>
#include <list>
#include <array>
#include <memory_resource>
#include <cstdint>
#include <cstddef>
#include <string_view>
#include <new>

// ============================================================
// Configuration
// ============================================================

constexpr std::uint32_t ELEMENT_COUNT = 100000;


// ============================================================
// Custom Counting Memory Resource
// ============================================================

class CountingResource final : public std::pmr::memory_resource
{
private:

    std::pmr::memory_resource* upstream_;

    std::size_t allocations_ = 0;
    std::size_t deallocations_ = 0;

    std::size_t total_bytes_allocated_ = 0;
    std::size_t outstanding_bytes_ = 0;


protected:

    void* do_allocate(
        std::size_t bytes,
        std::size_t alignment
    ) override
    {
        void* pointer =
            upstream_->allocate(bytes, alignment);

        ++allocations_;

        total_bytes_allocated_ += bytes;

        outstanding_bytes_ += bytes;

        return pointer;
    }


    void do_deallocate(
        void* pointer,
        std::size_t bytes,
        std::size_t alignment
    ) override
    {
        ++deallocations_;

        outstanding_bytes_ -= bytes;

        upstream_->deallocate(
            pointer,
            bytes,
            alignment
        );
    }


    bool do_is_equal(
        const std::pmr::memory_resource& other
    ) const noexcept override
    {
        return this == &other;
    }


public:

    explicit CountingResource(
        std::pmr::memory_resource* upstream =
            std::pmr::new_delete_resource()
    ) noexcept
        : upstream_(upstream)
    {
    }


    std::size_t allocations() const noexcept
    {
        return allocations_;
    }


    std::size_t deallocations() const noexcept
    {
        return deallocations_;
    }


    std::size_t total_bytes_allocated() const noexcept
    {
        return total_bytes_allocated_;
    }


    std::size_t outstanding_bytes() const noexcept
    {
        return outstanding_bytes_;
    }
};


// ============================================================
// Experiment A: Vector Allocation Behaviour
// ============================================================

void run_vector_experiment(
    std::string_view label,
    bool use_reserve
)
{
    std::cout << "\n=== " << label << " ===\n";

    CountingResource resource;

    {
        std::pmr::vector<std::uint32_t> values(&resource);

        if (use_reserve)
        {
            values.reserve(ELEMENT_COUNT);
        }

        for (std::uint32_t i = 0;
             i < ELEMENT_COUNT;
             ++i)
        {
            values.push_back(i);
        }

        std::cout << "Vector size: "
                  << values.size() << '\n';

        std::cout << "Vector capacity: "
                  << values.capacity() << '\n';

        std::cout << "Allocation count: "
                  << resource.allocations() << '\n';

        std::cout << "Deallocation count while alive: "
                  << resource.deallocations() << '\n';

        std::cout << "Total bytes allocated: "
                  << resource.total_bytes_allocated()
                  << '\n';

        std::cout << "Outstanding bytes while alive: "
                  << resource.outstanding_bytes() << '\n';
    }

    // Vector has now been destroyed.

    std::cout << "Deallocation count after destruction: "
              << resource.deallocations() << '\n';

    std::cout << "Outstanding bytes after destruction: "
              << resource.outstanding_bytes() << '\n';
}


// ============================================================
// Experiment B: Monotonic Buffer Resource
// ============================================================

void run_monotonic_experiment()
{
    std::cout << "\n=== MONOTONIC BUFFER RESOURCE ===\n";

    alignas(std::max_align_t)
    std::array<std::byte, 1024 * 1024> buffer{};

    std::pmr::monotonic_buffer_resource arena(
        buffer.data(),
        buffer.size(),
        std::pmr::null_memory_resource()
    );

    {
        std::pmr::vector<std::uint32_t> vertices(&arena);

        vertices.reserve(50000);

        for (std::uint32_t i = 0; i < 50000; ++i)
        {
            vertices.push_back(i);
        }

        std::cout << "Vector size: "
                  << vertices.size() << '\n';

        std::cout << "Vector capacity: "
                  << vertices.capacity() << '\n';

        std::cout << "Buffer capacity: "
                  << buffer.size() << " bytes\n";

        std::cout << "Element storage requested: "
                  << vertices.capacity() *
                     sizeof(std::uint32_t)
                  << " bytes\n";
    }

    // All containers using the arena have been destroyed.

    arena.release();

    std::cout << "Monotonic resource released.\n";
}


// ============================================================
// Experiment C: Unsynchronized Pool Resource
// ============================================================

void run_pool_experiment()
{
    std::cout << "\n=== UNSYNCHRONIZED POOL RESOURCE ===\n";

    std::pmr::unsynchronized_pool_resource pool;

    {
        std::pmr::list<std::uint32_t> vertices(&pool);

        for (std::uint32_t i = 0; i < 10000; ++i)
        {
            vertices.push_back(i);
        }

        std::cout << "Initial list size: "
                  << vertices.size() << '\n';

        // Remove the first 5000 elements.

        for (int i = 0; i < 5000; ++i)
        {
            vertices.pop_front();
        }

        std::cout << "After removal: "
                  << vertices.size() << '\n';

        // Allocate more nodes.

        for (std::uint32_t i = 0; i < 5000; ++i)
        {
            vertices.push_back(i + 10000);
        }

        std::cout << "After additional insertion: "
                  << vertices.size() << '\n';
    }

    // The list is destroyed before the pool.

    std::cout << "Pool experiment completed.\n";
}


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "========================================\n";

    std::cout << " GRAPHFORGE ALLOCATOR AND PMR STUDY\n";

    std::cout << "========================================\n";


    // --------------------------------------------------------
    // A. Vector without reserve
    // --------------------------------------------------------

    run_vector_experiment(
        "VECTOR WITHOUT RESERVE",
        false
    );


    // --------------------------------------------------------
    // B. Vector with reserve
    // --------------------------------------------------------

    run_vector_experiment(
        "VECTOR WITH RESERVE",
        true
    );


    // --------------------------------------------------------
    // C. Monotonic resource
    // --------------------------------------------------------

    run_monotonic_experiment();


    // --------------------------------------------------------
    // D. Unsynchronized pool resource
    // --------------------------------------------------------

    run_pool_experiment();


    // --------------------------------------------------------
    // E. Finished
    // --------------------------------------------------------

    std::cout << "\n========================================\n";

    std::cout << " EXPERIMENT COMPLETED\n";

    std::cout << "========================================\n";

    return 0;
}