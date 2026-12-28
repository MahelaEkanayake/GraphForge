#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <cstddef>
#include <string_view>
#include <type_traits>


// ============================================================
// 1. CUSTOM BUFFER WITH EXPLICIT MOVED-FROM STATE
// ============================================================

class Buffer
{
private:

    std::size_t size_;

    int* data_;


public:

    // --------------------------------------------------------
    // Constructor
    // --------------------------------------------------------

    explicit Buffer(std::size_t size)
        : size_(size),
          data_(size > 0 ? new int[size] : nullptr)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = static_cast<int>((i + 1) * 10);
        }
    }


    // --------------------------------------------------------
    // Destructor
    // --------------------------------------------------------

    ~Buffer()
    {
        delete[] data_;
    }


    // --------------------------------------------------------
    // Disable copying
    // --------------------------------------------------------

    Buffer(const Buffer&) = delete;

    Buffer& operator=(const Buffer&) = delete;


    // --------------------------------------------------------
    // Move constructor
    // --------------------------------------------------------

    Buffer(Buffer&& other) noexcept
        : size_(std::exchange(other.size_, 0)),
          data_(std::exchange(other.data_, nullptr))
    {
    }


    // --------------------------------------------------------
    // Move assignment
    // --------------------------------------------------------

    Buffer& operator=(Buffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] data_;

            size_ = std::exchange(other.size_, 0);

            data_ = std::exchange(other.data_, nullptr);
        }

        return *this;
    }


    // --------------------------------------------------------
    // Class invariant
    // --------------------------------------------------------

    bool invariant() const noexcept
    {
        return (size_ == 0) == (data_ == nullptr);
    }


    // --------------------------------------------------------
    // Empty state
    // --------------------------------------------------------

    bool empty() const noexcept
    {
        return size_ == 0;
    }


    // --------------------------------------------------------
    // Size
    // --------------------------------------------------------

    std::size_t size() const noexcept
    {
        return size_;
    }


    // --------------------------------------------------------
    // Reinitialize buffer
    // --------------------------------------------------------

    void reset(std::size_t new_size)
    {
        // Allocate new memory before releasing old memory.
        // This preserves the current object if allocation fails.

        int* new_data =
            new_size > 0 ? new int[new_size] : nullptr;

        for (std::size_t i = 0; i < new_size; ++i)
        {
            new_data[i] = static_cast<int>((i + 1) * 100);
        }

        delete[] data_;

        data_ = new_data;

        size_ = new_size;
    }


    // --------------------------------------------------------
    // Display
    // --------------------------------------------------------

    void display(std::string_view name) const
    {
        std::cout
            << name
            << ": size=" << size_
            << " | values: ";

        if (empty())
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
// 2. COMPILE-TIME VALIDATION
// ============================================================

static_assert(std::is_move_constructible_v<Buffer>);

static_assert(std::is_move_assignable_v<Buffer>);

static_assert(!std::is_copy_constructible_v<Buffer>);

static_assert(!std::is_copy_assignable_v<Buffer>);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: BUILT-IN INTEGER
    // --------------------------------------------------------

    std::cout << "=== BUILT-IN INTEGER ===\n";

    int source_number = 100;

    int destination_number = std::move(source_number);

    std::cout
        << "Source: "
        << source_number << '\n';

    std::cout
        << "Destination: "
        << destination_number << '\n';


    // --------------------------------------------------------
    // TEST 2: STD::STRING
    // --------------------------------------------------------

    std::cout << "\n=== STD::STRING ===\n";

    std::string source_string = "GraphForge";

    std::string destination_string =
        std::move(source_string);

    std::cout
        << "Destination: "
        << destination_string << '\n';

    // The source string is valid but its contents are
    // unspecified. Its size is safe to inspect.

    std::cout
        << "Moved-from source size (unspecified): "
        << source_string.size() << '\n';


    // Explicitly establish a known state.

    source_string.clear();

    source_string = "Reused String";

    std::cout
        << "Source after reuse: "
        << source_string << '\n';


    // --------------------------------------------------------
    // TEST 3: STD::VECTOR
    // --------------------------------------------------------

    std::cout << "\n=== STD::VECTOR ===\n";

    std::vector<int> source_vector{
        10, 20, 30, 40, 50
    };

    std::vector<int> destination_vector =
        std::move(source_vector);

    std::cout << "Destination values: ";

    for (int value : destination_vector)
    {
        std::cout << value << ' ';
    }

    std::cout << '\n';


    // The moved-from vector is valid but unspecified.

    std::cout
        << "Moved-from vector size (unspecified): "
        << source_vector.size() << '\n';


    // Explicitly reset the source.

    source_vector.clear();

    source_vector.push_back(99);

    std::cout << "Source after reuse: ";

    for (int value : source_vector)
    {
        std::cout << value << ' ';
    }

    std::cout << '\n';


    // --------------------------------------------------------
    // TEST 4: STD::UNIQUE_PTR
    // --------------------------------------------------------

    std::cout << "\n=== STD::UNIQUE_PTR ===\n";

    auto source_pointer =
        std::make_unique<int>(500);

    auto destination_pointer =
        std::move(source_pointer);


    std::cout
        << "Destination owns resource: "
        << (destination_pointer != nullptr)
        << '\n';

    std::cout
        << "Destination value: "
        << *destination_pointer << '\n';

    std::cout
        << "Source is nullptr: "
        << (source_pointer == nullptr)
        << '\n';


    // Reuse the moved-from unique_ptr.

    source_pointer = std::make_unique<int>(700);

    std::cout
        << "Reused source pointer value: "
        << *source_pointer << '\n';


    // --------------------------------------------------------
    // TEST 5: CUSTOM BUFFER
    // --------------------------------------------------------

    std::cout << "\n=== CUSTOM BUFFER ===\n";

    Buffer source_buffer(4);

    source_buffer.display("Source before move");

    Buffer destination_buffer(
        std::move(source_buffer)
    );

    destination_buffer.display("Destination after move");

    source_buffer.display("Source after move");


    std::cout
        << "Source invariant preserved: "
        << source_buffer.invariant()
        << '\n';

    std::cout
        << "Destination invariant preserved: "
        << destination_buffer.invariant()
        << '\n';


    // --------------------------------------------------------
    // TEST 6: REUSE CUSTOM MOVED-FROM OBJECT
    // --------------------------------------------------------

    std::cout << "\n=== REUSE CUSTOM MOVED-FROM OBJECT ===\n";

    source_buffer.reset(3);

    source_buffer.display("Reinitialized source");

    std::cout
        << "Source invariant after reset: "
        << source_buffer.invariant()
        << '\n';

    std::cout
        << "Destination remains unchanged: "
        << (destination_buffer.size() == 4)
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}