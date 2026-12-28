#include <iostream>
#include <cstddef>
#include <utility>
#include <type_traits>
#include <string_view>
#include <stdexcept>


// ============================================================
// BUFFER CLASS
// ============================================================

class Buffer
{
private:

    std::size_t size_;

    int* data_;


public:

    // --------------------------------------------------------
    // 1. CONSTRUCTOR
    // --------------------------------------------------------

    explicit Buffer(std::size_t size)
        : size_(size),
          data_(size > 0 ? new int[size] : nullptr)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = static_cast<int>((i + 1) * 10);
        }

        std::cout
            << "Buffer allocated: "
            << size_
            << " integers\n";
    }


    // --------------------------------------------------------
    // 2. DESTRUCTOR
    // --------------------------------------------------------

    ~Buffer()
    {
        delete[] data_;
    }


    // --------------------------------------------------------
    // 3. DISABLE COPY CONSTRUCTION
    // --------------------------------------------------------

    Buffer(const Buffer& other) = delete;


    // --------------------------------------------------------
    // 4. DISABLE COPY ASSIGNMENT
    // --------------------------------------------------------

    Buffer& operator=(const Buffer& other) = delete;


    // --------------------------------------------------------
    // 5. MOVE CONSTRUCTOR
    // --------------------------------------------------------

    Buffer(Buffer&& other)
        : size_(other.size_),
          data_(other.data_)
    {
        std::cout
            << "Move constructor called\n";

        // Transfer ownership to the destination.

        other.size_ = 0;

        other.data_ = nullptr;

        std::cout
            << "Ownership transferred: "
            << size_
            << " integers\n";
    }


    // --------------------------------------------------------
    // 6. MOVE ASSIGNMENT
    // --------------------------------------------------------

    // Intentionally unavailable in this lesson.
    // We will implement it in Lesson 03.

    Buffer& operator=(Buffer&& other) = delete;


    // --------------------------------------------------------
    // 7. ACCESSORS
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return size_;
    }


    int& at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Buffer index out of range");
        }

        return data_[index];
    }


    const int& at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Buffer index out of range");
        }

        return data_[index];
    }


    // --------------------------------------------------------
    // 8. DISPLAY BUFFER
    // --------------------------------------------------------

    void display(std::string_view name) const
    {
        std::cout
            << name
            << ": size=" << size_
            << " | data="
            << static_cast<const void*>(data_)
            << " | values: ";

        if (size_ == 0)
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
// COMPILE-TIME VALIDATION
// ============================================================

static_assert(std::is_move_constructible_v<Buffer>);

static_assert(!std::is_copy_constructible_v<Buffer>);

static_assert(!std::is_copy_assignable_v<Buffer>);

static_assert(!std::is_move_assignable_v<Buffer>);


// ============================================================
// MAIN
// ============================================================

int main()
{
    // --------------------------------------------------------
    // TEST 1: CREATE SOURCE OBJECT
    // --------------------------------------------------------

    std::cout << "=== CREATE SOURCE BUFFER ===\n";

    Buffer source(5);

    source.display("Source before move");


    // --------------------------------------------------------
    // TEST 2: MOVE CONSTRUCTION
    // --------------------------------------------------------

    std::cout << "\n=== MOVE CONSTRUCTION ===\n";

    Buffer destination(std::move(source));


    // --------------------------------------------------------
    // TEST 3: INSPECT DESTINATION
    // --------------------------------------------------------

    std::cout << "\n=== DESTINATION AFTER MOVE ===\n";

    destination.display("Destination");


    // --------------------------------------------------------
    // TEST 4: INSPECT MOVED-FROM SOURCE
    // --------------------------------------------------------

    std::cout << "\n=== SOURCE AFTER MOVE ===\n";

    source.display("Source");


    // --------------------------------------------------------
    // TEST 5: VERIFY RESOURCE OWNERSHIP
    // --------------------------------------------------------

    std::cout << "\n=== RESOURCE OWNERSHIP ===\n";

    std::cout
        << "Destination owns 5 elements: "
        << (destination.size() == 5)
        << '\n';

    std::cout
        << "Source owns 0 elements: "
        << (source.size() == 0)
        << '\n';


    // --------------------------------------------------------
    // TEST 6: MODIFY DESTINATION
    // --------------------------------------------------------

    std::cout << "\n=== MODIFY DESTINATION ===\n";

    destination.at(0) = 999;

    destination.display("Modified destination");


    // --------------------------------------------------------
    // TEST 7: REUSE MOVED-FROM SOURCE
    // --------------------------------------------------------

    std::cout << "\n=== MOVED-FROM SOURCE STATE ===\n";

    // The moved-from object remains alive and destructible.
    // Its current implementation has a well-defined empty state.

    source.display("Source remains valid");


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}