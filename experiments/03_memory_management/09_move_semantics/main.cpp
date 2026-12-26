#include <iostream>
#include <initializer_list>
#include <cstddef>
#include <utility>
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

        std::cout << "[COPY CONSTRUCTOR] Deep copy\n";
    }


    // --------------------------------------------------------
    // Move Constructor
    // --------------------------------------------------------

    GraphWeights(GraphWeights&& other) noexcept
        : size_(std::exchange(other.size_, 0)),
          weights_(std::exchange(other.weights_, nullptr))
    {
        std::cout << "[MOVE CONSTRUCTOR] Ownership transferred\n";
    }


    // --------------------------------------------------------
    // Copy Assignment Operator
    // --------------------------------------------------------

    GraphWeights& operator=(const GraphWeights& other)
    {
        std::cout << "[COPY ASSIGNMENT] Invoked\n";

        if (this == &other)
        {
            std::cout << "[COPY ASSIGNMENT] Self-assignment\n";

            return *this;
        }

        int* new_weights =
            other.size_ > 0 ? new int[other.size_] : nullptr;

        for (std::size_t i = 0; i < other.size_; ++i)
        {
            new_weights[i] = other.weights_[i];
        }

        delete[] weights_;

        weights_ = new_weights;
        size_ = other.size_;

        std::cout << "[COPY ASSIGNMENT] Completed\n";

        return *this;
    }


    // --------------------------------------------------------
    // Move Assignment Operator
    // --------------------------------------------------------

    GraphWeights& operator=(GraphWeights&& other) noexcept
    {
        std::cout << "[MOVE ASSIGNMENT] Invoked\n";

        if (this == &other)
        {
            std::cout << "[MOVE ASSIGNMENT] Self-move detected\n";

            return *this;
        }

        // Release the destination's existing resource.
        delete[] weights_;

        // Transfer ownership from the source.
        weights_ = std::exchange(other.weights_, nullptr);

        size_ = std::exchange(other.size_, 0);

        std::cout << "[MOVE ASSIGNMENT] Ownership transferred\n";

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

        if (size_ == 0)
        {
            std::cout << "<empty>";
        }

        for (std::size_t i = 0; i < size_; ++i)
        {
            std::cout << weights_[i] << " ";
        }

        std::cout << '\n';
    }


    // --------------------------------------------------------
    // Inspect Storage Address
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
    // --------------------------------------------------------
    // 1. Create Original Object
    // --------------------------------------------------------

    std::cout << "=== Create Original ===\n";

    GraphWeights original{10, 20, 30};

    original.print("Original");


    // --------------------------------------------------------
    // 2. Move Constructor
    // --------------------------------------------------------

    std::cout << "\n=== Move Constructor ===\n";

    const void* original_storage = original.storage_address();

    GraphWeights moved(std::move(original));

    moved.print("Moved");

    original.print("Original after move");

    std::cout << "Original storage: "
              << original_storage << '\n';

    std::cout << "Moved storage:    "
              << moved.storage_address() << '\n';


    // --------------------------------------------------------
    // 3. Move Assignment
    // --------------------------------------------------------

    std::cout << "\n=== Move Assignment ===\n";

    GraphWeights destination{100, 200};

    destination.print("Destination before move");

    destination = std::move(moved);

    destination.print("Destination after move");

    moved.print("Source after move");


    // --------------------------------------------------------
    // 4. Reuse Moved-From Object
    // --------------------------------------------------------

    std::cout << "\n=== Reuse Moved-From Object ===\n";

    moved = GraphWeights{7, 8, 9};

    moved.print("Moved-from object after reassignment");


    // --------------------------------------------------------
    // 5. Move Assignment Self-Check
    // --------------------------------------------------------

    std::cout << "\n=== Self-Move Demonstration ===\n";

    destination = std::move(destination);

    destination.print("Destination after self-move check");


    // --------------------------------------------------------
    // 6. Program Ending
    // --------------------------------------------------------

    std::cout << "\n=== Main Function Ending ===\n";

    return 0;
}