#include <iostream>
#include <vector>
#include <algorithm>
#include <cstddef>
#include <utility>
#include <type_traits>
#include <string_view>


// ============================================================
// 1. RULE OF FIVE IMPLEMENTATION
// ============================================================

class RuleOfFiveBuffer
{
private:

    std::size_t size_;

    int* data_;


public:

    // --------------------------------------------------------
    // Constructor
    // --------------------------------------------------------

    explicit RuleOfFiveBuffer(std::size_t size)
        : size_(size),
          data_(size > 0 ? new int[size] : nullptr)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            data_[i] = static_cast<int>((i + 1) * 10);
        }

        std::cout << "RuleOfFiveBuffer constructed\n";
    }


    // --------------------------------------------------------
    // Destructor
    // --------------------------------------------------------

    ~RuleOfFiveBuffer()
    {
        delete[] data_;
    }


    // --------------------------------------------------------
    // Copy constructor
    // --------------------------------------------------------

    RuleOfFiveBuffer(const RuleOfFiveBuffer& other)
        : size_(other.size_),
          data_(other.size_ > 0 ? new int[other.size_] : nullptr)
    {
        if (size_ > 0)
        {
            std::copy_n(other.data_, size_, data_);
        }

        std::cout << "Copy constructor called\n";
    }


    // --------------------------------------------------------
    // Copy assignment
    // --------------------------------------------------------

    RuleOfFiveBuffer& operator=(
        const RuleOfFiveBuffer& other)
    {
        if (this != &other)
        {
            // Allocate and copy before releasing current memory.
            int* new_data =
                other.size_ > 0 ? new int[other.size_] : nullptr;

            if (other.size_ > 0)
            {
                std::copy_n(other.data_, other.size_, new_data);
            }

            delete[] data_;

            data_ = new_data;
            size_ = other.size_;
        }

        std::cout << "Copy assignment called\n";

        return *this;
    }


    // --------------------------------------------------------
    // Move constructor
    // --------------------------------------------------------

    RuleOfFiveBuffer(RuleOfFiveBuffer&& other) noexcept
        : size_(std::exchange(other.size_, 0)),
          data_(std::exchange(other.data_, nullptr))
    {
        std::cout << "Move constructor called\n";
    }


    // --------------------------------------------------------
    // Move assignment
    // --------------------------------------------------------

    RuleOfFiveBuffer& operator=(
        RuleOfFiveBuffer&& other) noexcept
    {
        if (this != &other)
        {
            delete[] data_;

            size_ = std::exchange(other.size_, 0);

            data_ = std::exchange(other.data_, nullptr);
        }

        std::cout << "Move assignment called\n";

        return *this;
    }


    // --------------------------------------------------------
    // Accessors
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
            throw std::out_of_range("Buffer index out of range");
        }

        return data_[index];
    }


    // --------------------------------------------------------
    // Display
    // --------------------------------------------------------

    void display(std::string_view name) const
    {
        std::cout
            << name
            << ": size=" << size_
            << " | data=" << data_address()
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
// 2. RULE OF ZERO IMPLEMENTATION
// ============================================================

class RuleOfZeroBuffer
{
private:

    std::vector<int> data_;


public:

    explicit RuleOfZeroBuffer(std::size_t size)
        : data_(size)
    {
        for (std::size_t i = 0; i < size; ++i)
        {
            data_[i] = static_cast<int>((i + 1) * 10);
        }
    }


    // No destructor.
    // No copy constructor.
    // No copy assignment.
    // No move constructor.
    // No move assignment.

    std::size_t size() const noexcept
    {
        return data_.size();
    }


    const void* data_address() const noexcept
    {
        return data_.data();
    }


    int& at(std::size_t index)
    {
        return data_.at(index);
    }


    void display(std::string_view name) const
    {
        std::cout
            << name
            << ": size=" << data_.size()
            << " | data="
            << static_cast<const void*>(data_.data())
            << " | values: ";

        if (data_.empty())
        {
            std::cout << "<empty>";
        }
        else
        {
            for (int value : data_)
            {
                std::cout << value << ' ';
            }
        }

        std::cout << '\n';
    }
};


// ============================================================
// 3. COMPILE-TIME VALIDATION
// ============================================================

static_assert(
    std::is_copy_constructible_v<RuleOfFiveBuffer>
);

static_assert(
    std::is_copy_assignable_v<RuleOfFiveBuffer>
);

static_assert(
    std::is_nothrow_move_constructible_v<RuleOfFiveBuffer>
);

static_assert(
    std::is_nothrow_move_assignable_v<RuleOfFiveBuffer>
);


static_assert(
    std::is_copy_constructible_v<RuleOfZeroBuffer>
);

static_assert(
    std::is_copy_assignable_v<RuleOfZeroBuffer>
);

static_assert(
    std::is_move_constructible_v<RuleOfZeroBuffer>
);

static_assert(
    std::is_move_assignable_v<RuleOfZeroBuffer>
);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: RULE OF FIVE - COPY CONSTRUCTION
    // --------------------------------------------------------

    std::cout << "=== RULE OF FIVE: COPY CONSTRUCTION ===\n";

    RuleOfFiveBuffer original(4);

    RuleOfFiveBuffer copied(original);

    original.display("Original");

    copied.display("Copied");


    std::cout
        << "Independent allocations: "
        << (original.data_address() != copied.data_address())
        << '\n';


    // Modify the copy.

    copied.at(0) = 999;

    std::cout
        << "Original first element: "
        << original.at(0) << '\n';

    std::cout
        << "Copied first element: "
        << copied.at(0) << '\n';


    // --------------------------------------------------------
    // TEST 2: RULE OF FIVE - COPY ASSIGNMENT
    // --------------------------------------------------------

    std::cout << "\n=== RULE OF FIVE: COPY ASSIGNMENT ===\n";

    RuleOfFiveBuffer copy_target(2);

    copy_target = original;

    copy_target.display("Copy target");


    std::cout
        << "Independent copy assignment: "
        << (copy_target.data_address() != original.data_address())
        << '\n';


    // --------------------------------------------------------
    // TEST 3: RULE OF FIVE - MOVE CONSTRUCTION
    // --------------------------------------------------------

    std::cout << "\n=== RULE OF FIVE: MOVE CONSTRUCTION ===\n";

    const void* original_address = original.data_address();

    RuleOfFiveBuffer moved(std::move(original));

    moved.display("Moved destination");

    original.display("Moved-from original");


    std::cout
        << "Original allocation transferred: "
        << (moved.data_address() == original_address)
        << '\n';


    // --------------------------------------------------------
    // TEST 4: RULE OF FIVE - MOVE ASSIGNMENT
    // --------------------------------------------------------

    std::cout << "\n=== RULE OF FIVE: MOVE ASSIGNMENT ===\n";

    RuleOfFiveBuffer move_source(5);

    RuleOfFiveBuffer move_target(2);

    const void* source_address = move_source.data_address();

    move_target = std::move(move_source);

    move_target.display("Move target");

    move_source.display("Move source");


    std::cout
        << "Move assignment transferred allocation: "
        << (move_target.data_address() == source_address)
        << '\n';


    // --------------------------------------------------------
    // TEST 5: RULE OF ZERO - COPYING
    // --------------------------------------------------------

    std::cout << "\n=== RULE OF ZERO: COPYING ===\n";

    RuleOfZeroBuffer modern_original(4);

    RuleOfZeroBuffer modern_copy(modern_original);

    modern_copy.at(0) = 777;

    modern_original.display("Modern original");

    modern_copy.display("Modern copy");


    std::cout
        << "Independent vector copies: "
        << (
            modern_original.data_address() !=
            modern_copy.data_address()
        )
        << '\n';


    // --------------------------------------------------------
    // TEST 6: RULE OF ZERO - MOVING
    // --------------------------------------------------------

    std::cout << "\n=== RULE OF ZERO: MOVING ===\n";

    RuleOfZeroBuffer modern_moved(
        std::move(modern_original)
    );

    modern_moved.display("Modern moved destination");


    // The source is valid but its state is unspecified.
    // Reassign it before using its contents.

    modern_original = RuleOfZeroBuffer(2);

    modern_original.display("Reused moved-from object");


    // --------------------------------------------------------
    // TEST 7: SPECIAL MEMBER FUNCTION VALIDATION
    // --------------------------------------------------------

    std::cout << "\n=== SPECIAL MEMBER FUNCTION VALIDATION ===\n";

    std::cout
        << "RuleOfFive copy constructible: "
        << std::is_copy_constructible_v<RuleOfFiveBuffer>
        << '\n';

    std::cout
        << "RuleOfFive move constructible: "
        << std::is_move_constructible_v<RuleOfFiveBuffer>
        << '\n';

    std::cout
        << "RuleOfZero copy constructible: "
        << std::is_copy_constructible_v<RuleOfZeroBuffer>
        << '\n';

    std::cout
        << "RuleOfZero move constructible: "
        << std::is_move_constructible_v<RuleOfZeroBuffer>
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}