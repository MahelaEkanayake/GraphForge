#include <iostream>
#include <initializer_list>
#include <cstddef>
#include <stdexcept>

// ============================================================
// Graph Weights
// ============================================================

class GraphWeights
{
private:
    std::size_t size_;
    int* weights_;

public:

    // --------------------------------------------------------
    // Regular Constructor
    // --------------------------------------------------------

    GraphWeights(std::initializer_list<int> values)
        : size_(values.size()),
          weights_(size_ > 0 ? new int[size_] : nullptr)
    {
        std::size_t index = 0;

        for (int value : values)
        {
            weights_[index++] = value;
        }

        std::cout << "[CONSTRUCTOR] GraphWeights created\n";
    }


    // --------------------------------------------------------
    // Copy Constructor
    // --------------------------------------------------------

    GraphWeights(const GraphWeights& other)
        : size_(other.size_),
          weights_(size_ > 0 ? new int[size_] : nullptr)
    {
        for (std::size_t i = 0; i < size_; ++i)
        {
            weights_[i] = other.weights_[i];
        }

        std::cout << "[COPY CONSTRUCTOR] Deep copy created\n";
    }


    // --------------------------------------------------------
    // Copy Assignment Operator
    // --------------------------------------------------------

    GraphWeights& operator=(const GraphWeights& other)
    {
        std::cout << "[COPY ASSIGNMENT] Invoked\n";

        // Prevent self-assignment.
        if (this == &other)
        {
            std::cout << "[COPY ASSIGNMENT] Self-assignment detected\n";

            return *this;
        }

        // Allocate new storage before releasing existing storage.
        int* new_weights =
            other.size_ > 0 ? new int[other.size_] : nullptr;

        // Copy the contents.
        for (std::size_t i = 0; i < other.size_; ++i)
        {
            new_weights[i] = other.weights_[i];
        }

        // Release the destination's previous allocation.
        delete[] weights_;

        // Take ownership of the new allocation.
        weights_ = new_weights;
        size_ = other.size_;

        std::cout << "[COPY ASSIGNMENT] Deep copy completed\n";

        return *this;
    }


    // --------------------------------------------------------
    // Destructor
    // --------------------------------------------------------

    ~GraphWeights()
    {
        std::cout << "[DESTRUCTOR] GraphWeights destroyed\n";

        delete[] weights_;
    }


    // --------------------------------------------------------
    // Modify Weight
    // --------------------------------------------------------

    void set_weight(std::size_t index, int value)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Invalid weight index");
        }

        weights_[index] = value;
    }


    // --------------------------------------------------------
    // Print Weights
    // --------------------------------------------------------

    void print(const char* label) const
    {
        std::cout << label << ": ";

        for (std::size_t i = 0; i < size_; ++i)
        {
            std::cout << weights_[i] << " ";
        }

        std::cout << '\n';
    }


    // --------------------------------------------------------
    // Get Storage Address
    // --------------------------------------------------------

    const void* storage_address() const noexcept
    {
        return static_cast<const void*>(weights_);
    }
};


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "=== Create Original Graph Weights ===\n";

    GraphWeights original{10, 20, 30};

    original.print("Original");


    // --------------------------------------------------------
    // 1. Copy Constructor
    // --------------------------------------------------------

    std::cout << "\n=== Copy Constructor ===\n";

    GraphWeights copied(original);

    copied.print("Copied");

    std::cout << "Original storage: "
              << original.storage_address() << '\n';

    std::cout << "Copied storage:   "
              << copied.storage_address() << '\n';

    copied.set_weight(0, 999);

    original.print("Original after modifying copy");

    copied.print("Copied after modification");


    // --------------------------------------------------------
    // 2. Copy Assignment
    // --------------------------------------------------------

    std::cout << "\n=== Copy Assignment ===\n";

    GraphWeights assigned{1, 2};

    assigned.print("Before assignment");

    assigned = original;

    assigned.print("After assignment");


    // --------------------------------------------------------
    // 3. Verify Independent Storage
    // --------------------------------------------------------

    std::cout << "\n=== Independent Storage ===\n";

    assigned.set_weight(1, 777);

    original.print("Original");

    assigned.print("Assigned");


    // --------------------------------------------------------
    // 4. Self Assignment
    // --------------------------------------------------------

    std::cout << "\n=== Self Assignment ===\n";

    assigned = assigned;

    assigned.print("After self-assignment");


    // --------------------------------------------------------
    // 5. Program Ending
    // --------------------------------------------------------

    std::cout << "\n=== Main Function Ending ===\n";

    return 0;
}