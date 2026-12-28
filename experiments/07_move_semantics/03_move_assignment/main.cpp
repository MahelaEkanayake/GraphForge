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
    // 3. DISABLE COPYING
    // --------------------------------------------------------

    Buffer(const Buffer&) = delete;

    Buffer& operator=(const Buffer&) = delete;


    // --------------------------------------------------------
    // 4. MOVE CONSTRUCTOR
    // --------------------------------------------------------

    Buffer(Buffer&& other) noexcept
        : size_(other.size_),
          data_(other.data_)
    {
        other.size_ = 0;

        other.data_ = nullptr;
    }


    // --------------------------------------------------------
    // 5. MOVE ASSIGNMENT OPERATOR
    // --------------------------------------------------------

    Buffer& operator=(Buffer&& other) noexcept
    {
        // Protect against self-move assignment.

        if (this != &other)
        {
            // Release resources currently owned by destination.

            delete[] data_;


            // Transfer ownership from source.

            size_ = other.size_;

            data_ = other.data_;


            // Reset moved-from object.

            other.size_ = 0;

            other.data_ = nullptr;
        }

        // Return destination object.

        return *this;
    }


    // --------------------------------------------------------
    // 6. ACCESSORS
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return size_;
    }


    const void* data_address() const noexcept
    {
        return static_cast<const void*>(data_);
    }


    int& at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range(
                "Buffer index out of range"
            );
        }

        return data_[index];
    }


    const int& at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range(
                "Buffer index out of range"
            );
        }

        return data_[index];
    }


    // --------------------------------------------------------
    // 7. DISPLAY
    // --------------------------------------------------------

    void display(std::string_view name) const
    {
        std::cout
            << name
            << ": size=" << size_
            << " | data="
            << data_address()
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

static_assert(std::is_nothrow_move_constructible_v<Buffer>);

static_assert(std::is_nothrow_move_assignable_v<Buffer>);

static_assert(!std::is_copy_constructible_v<Buffer>);

static_assert(!std::is_copy_assignable_v<Buffer>);

static_assert(std::is_move_constructible_v<Buffer>);

static_assert(std::is_move_assignable_v<Buffer>);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: CREATE SOURCE AND DESTINATION
    // --------------------------------------------------------

    std::cout << "=== CREATE SOURCE AND DESTINATION ===\n";

    Buffer source(5);

    Buffer destination(3);

    source.display("Source before move");

    destination.display("Destination before move");


    // Remember the source's allocation address.

    const void* incoming_address = source.data_address();


    // --------------------------------------------------------
    // TEST 2: MOVE ASSIGNMENT
    // --------------------------------------------------------

    std::cout << "\n=== MOVE ASSIGNMENT ===\n";

    destination = std::move(source);

    std::cout << "Move assignment completed\n";


    // --------------------------------------------------------
    // TEST 3: INSPECT DESTINATION
    // --------------------------------------------------------

    std::cout << "\n=== DESTINATION AFTER MOVE ===\n";

    destination.display("Destination");


    // --------------------------------------------------------
    // TEST 4: INSPECT SOURCE
    // --------------------------------------------------------

    std::cout << "\n=== SOURCE AFTER MOVE ===\n";

    source.display("Source");


    // --------------------------------------------------------
    // TEST 5: VERIFY RESOURCE TRANSFER
    // --------------------------------------------------------

    std::cout << "\n=== OWNERSHIP VERIFICATION ===\n";

    std::cout
        << "Destination adopted source allocation: "
        << (destination.data_address() == incoming_address)
        << '\n';

    std::cout
        << "Destination owns 5 elements: "
        << (destination.size() == 5)
        << '\n';

    std::cout
        << "Source is empty: "
        << (source.size() == 0 &&
            source.data_address() == nullptr)
        << '\n';


    // --------------------------------------------------------
    // TEST 6: MODIFY DESTINATION
    // --------------------------------------------------------

    std::cout << "\n=== MODIFY DESTINATION ===\n";

    destination.at(0) = 999;

    destination.display("Destination");


    // --------------------------------------------------------
    // TEST 7: SELF-MOVE ASSIGNMENT
    // --------------------------------------------------------

    std::cout << "\n=== SELF-MOVE ASSIGNMENT ===\n";

    // Create another reference to the same object.

    Buffer& alias = destination;

    const void* address_before = destination.data_address();

    const std::size_t size_before = destination.size();

    const int first_value_before = destination.at(0);


    destination = std::move(alias);


    std::cout
        << "Self-move leaves destination unchanged: "
        << (
            destination.data_address() == address_before &&
            destination.size() == size_before &&
            destination.at(0) == first_value_before
        )
        << '\n';

    destination.display("Destination after self-move");


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}