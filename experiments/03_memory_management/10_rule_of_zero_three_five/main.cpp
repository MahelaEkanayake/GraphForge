#include <iostream>
#include <vector>
#include <initializer_list>
#include <cstddef>
#include <utility>
#include <stdexcept>

// ============================================================
// Graph Weights — Rule of Zero
// ============================================================

class GraphWeights
{
private:
    std::vector<int> weights_;

public:

    // Ordinary constructor.
    explicit GraphWeights(std::initializer_list<int> values)
        : weights_(values)
    {
        std::cout << "[CONSTRUCTOR] GraphWeights created\n";
    }


    // No custom destructor.
    // No custom copy constructor.
    // No custom copy assignment.
    // No custom move constructor.
    // No custom move assignment.


    void set_weight(std::size_t index, int value)
    {
        if (index >= weights_.size())
        {
            throw std::out_of_range("Invalid weight index");
        }

        weights_[index] = value;
    }


    void assign(std::initializer_list<int> values)
    {
        weights_.assign(values);
    }


    void clear()
    {
        weights_.clear();
    }


    void print(const char* label) const
    {
        std::cout << label << ": ";

        if (weights_.empty())
        {
            std::cout << "<empty>";
        }

        for (int weight : weights_)
        {
            std::cout << weight << " ";
        }

        std::cout << '\n';
    }


    std::size_t size() const noexcept
    {
        return weights_.size();
    }


    const void* storage_address() const noexcept
    {
        return static_cast<const void*>(weights_.data());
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
    // 2. Copy Construction
    // --------------------------------------------------------

    std::cout << "\n=== Copy Construction ===\n";

    GraphWeights copied(original);

    copied.print("Copied");

    std::cout << "Original storage: "
              << original.storage_address() << '\n';

    std::cout << "Copied storage:   "
              << copied.storage_address() << '\n';

    copied.set_weight(0, 999);

    original.print("Original after copy modification");

    copied.print("Copied after modification");


    // --------------------------------------------------------
    // 3. Copy Assignment
    // --------------------------------------------------------

    std::cout << "\n=== Copy Assignment ===\n";

    GraphWeights assigned{1, 2};

    assigned = original;

    assigned.print("Assigned");

    assigned.set_weight(1, 777);

    original.print("Original");

    assigned.print("Assigned after modification");


    // --------------------------------------------------------
    // 4. Move Construction
    // --------------------------------------------------------

    std::cout << "\n=== Move Construction ===\n";

    GraphWeights moved(std::move(original));

    moved.print("Moved");

    std::cout << "Moved-from object size: "
              << original.size() << '\n';


    // --------------------------------------------------------
    // 5. Move Assignment
    // --------------------------------------------------------

    std::cout << "\n=== Move Assignment ===\n";

    GraphWeights destination{100, 200};

    destination = std::move(moved);

    destination.print("Destination");

    std::cout << "Moved-from object size: "
              << moved.size() << '\n';


    // --------------------------------------------------------
    // 6. Reuse Moved-from Objects
    // --------------------------------------------------------

    std::cout << "\n=== Reuse Moved-from Objects ===\n";

    original.assign({7, 8, 9});

    moved.assign({40, 50});

    original.print("Reused original");

    moved.print("Reused moved");


    // --------------------------------------------------------
    // 7. Automatic Resource Cleanup
    // --------------------------------------------------------

    std::cout << "\n=== Main Function Ending ===\n";

    return 0;
}