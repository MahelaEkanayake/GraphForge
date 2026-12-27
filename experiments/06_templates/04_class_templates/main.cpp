#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// =============================================================
// TEMPLATE 1: VALUE BOX
// =============================================================

template <typename T>
class ValueBox
{
private:
    T value_;

public:
    explicit ValueBox(T value);

    const T& get() const;

    void set(T value);
};


// Constructor definition outside the class.
template <typename T>
ValueBox<T>::ValueBox(T value)
    : value_(std::move(value))
{
}


// Getter definition outside the class.
template <typename T>
const T& ValueBox<T>::get() const
{
    return value_;
}


// Setter definition outside the class.
template <typename T>
void ValueBox<T>::set(T value)
{
    value_ = std::move(value);
}


// =============================================================
// TEMPLATE 2: GENERIC PAIR
// =============================================================

template <typename T, typename U>
class Pair
{
private:
    T first_;
    U second_;

public:
    Pair(T first, U second)
        : first_(std::move(first)),
          second_(std::move(second))
    {
    }

    const T& first() const
    {
        return first_;
    }

    const U& second() const
    {
        return second_;
    }
};


// =============================================================
// TEMPLATE 3: DYNAMIC ARRAY
// =============================================================

template <typename T>
class DynamicArray
{
private:
    std::vector<T> elements_;

public:
    DynamicArray() = default;

    explicit DynamicArray(std::size_t initial_capacity)
    {
        elements_.reserve(initial_capacity);
    }

    void push_back(const T& value)
    {
        elements_.push_back(value);
    }

    void push_back(T&& value)
    {
        elements_.push_back(std::move(value));
    }

    T& at(std::size_t index)
    {
        return elements_.at(index);
    }

    const T& at(std::size_t index) const
    {
        return elements_.at(index);
    }

    T& operator[](std::size_t index)
    {
        return elements_[index];
    }

    const T& operator[](std::size_t index) const
    {
        return elements_[index];
    }

    std::size_t size() const noexcept
    {
        return elements_.size();
    }

    std::size_t capacity() const noexcept
    {
        return elements_.capacity();
    }

    bool empty() const noexcept
    {
        return elements_.empty();
    }

    void clear() noexcept
    {
        elements_.clear();
    }
};


// =============================================================
// TEMPLATE 4: GENERIC ARRAY DISPLAY
// =============================================================

template <typename T>
void display_array(const DynamicArray<T>& values)
{
    for (std::size_t i = 0; i < values.size(); ++i)
    {
        std::cout << values.at(i) << ' ';
    }

    std::cout << '\n';
}


// =============================================================
// GRAPHFORGE DATA STRUCTURE
// =============================================================

struct NodeMetric
{
    std::size_t id;
    std::size_t degree;
};


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // EXPERIMENT 1: VALUE BOX WITH DIFFERENT TYPES
    // =========================================================

    std::cout << "\n=== VALUE BOX: DIFFERENT TYPES ===\n";

    ValueBox<int> integer_box(100);

    ValueBox<double> double_box(3.14159);

    ValueBox<std::string> string_box("GraphForge");

    std::cout << "Integer box: "
              << integer_box.get() << '\n';

    std::cout << "Double box: "
              << double_box.get() << '\n';

    std::cout << "String box: "
              << string_box.get() << '\n';


    // =========================================================
    // EXPERIMENT 2: MODIFY BOX CONTENTS
    // =========================================================

    std::cout << "\n=== VALUE BOX: MODIFY VALUES ===\n";

    integer_box.set(500);

    double_box.set(2.71828);

    string_box.set("Templates");

    std::cout << "Updated integer: "
              << integer_box.get() << '\n';

    std::cout << "Updated double: "
              << double_box.get() << '\n';

    std::cout << "Updated string: "
              << string_box.get() << '\n';


    // =========================================================
    // EXPERIMENT 3: MULTIPLE TYPE PARAMETERS
    // =========================================================

    std::cout << "\n=== GENERIC PAIR ===\n";

    Pair<int, double> measurement(10, 3.14);

    Pair<std::string, int> node_information(
        "Node A",
        5
    );

    std::cout << "Measurement: "
              << measurement.first()
              << ", "
              << measurement.second() << '\n';

    std::cout << "Node information: "
              << node_information.first()
              << ", "
              << node_information.second() << '\n';


    // =========================================================
    // EXPERIMENT 4: DYNAMIC ARRAY WITH INTEGERS
    // =========================================================

    std::cout << "\n=== DYNAMIC ARRAY: INTEGER ===\n";

    DynamicArray<int> integers(10);

    integers.push_back(10);
    integers.push_back(20);
    integers.push_back(30);
    integers.push_back(40);

    std::cout << "Elements: ";
    display_array(integers);

    std::cout << "Size: "
              << integers.size() << '\n';

    std::cout << "Capacity: "
              << integers.capacity() << '\n';

    std::cout << "Element at index 2: "
              << integers.at(2) << '\n';


    // =========================================================
    // EXPERIMENT 5: DYNAMIC ARRAY WITH DOUBLES
    // =========================================================

    std::cout << "\n=== DYNAMIC ARRAY: DOUBLE ===\n";

    DynamicArray<double> weights;

    weights.push_back(0.5);
    weights.push_back(1.2);
    weights.push_back(2.5);

    std::cout << "Weights: ";
    display_array(weights);


    // =========================================================
    // EXPERIMENT 6: DYNAMIC ARRAY WITH STRINGS
    // =========================================================

    std::cout << "\n=== DYNAMIC ARRAY: STRING ===\n";

    DynamicArray<std::string> labels;

    labels.push_back(std::string("Graph"));
    labels.push_back(std::string("Templates"));
    labels.push_back(std::string("GraphForge"));

    std::cout << "Labels: ";
    display_array(labels);


    // =========================================================
    // EXPERIMENT 7: MOVE INSERTION
    // =========================================================

    std::cout << "\n=== DYNAMIC ARRAY: MOVE INSERTION ===\n";

    std::string temporary_label = "Move semantics";

    labels.push_back(std::move(temporary_label));

    std::cout << "Labels after insertion: ";
    display_array(labels);

    std::cout << "Original string after move: "
              << temporary_label << '\n';


    // =========================================================
    // EXPERIMENT 8: CONST CORRECTNESS
    // =========================================================

    std::cout << "\n=== CONST CORRECTNESS ===\n";

    const DynamicArray<int>& read_only = integers;

    std::cout << "First element: "
              << read_only.at(0) << '\n';

    std::cout << "Array size: "
              << read_only.size() << '\n';


    // =========================================================
    // EXPERIMENT 9: DISTINCT CLASS TEMPLATE TYPES
    // =========================================================

    std::cout << "\n=== CLASS TEMPLATE TYPE IDENTITIES ===\n";

    static_assert(
        !std::is_same_v<
            ValueBox<int>,
            ValueBox<double>
        >
    );

    static_assert(
        !std::is_same_v<
            DynamicArray<int>,
            DynamicArray<double>
        >
    );

    std::cout << std::boolalpha;

    std::cout << "ValueBox<int> differs from ValueBox<double>: "
              << !std::is_same_v<
                     ValueBox<int>,
                     ValueBox<double>
                 >
              << '\n';

    std::cout << "DynamicArray<int> differs from DynamicArray<double>: "
              << !std::is_same_v<
                     DynamicArray<int>,
                     DynamicArray<double>
                 >
              << '\n';


    // =========================================================
    // EXPERIMENT 10: GRAPHFORGE NODE METRIC STORAGE
    // =========================================================

    std::cout << "\n=== GRAPHFORGE NODE METRIC STORAGE ===\n";

    DynamicArray<NodeMetric> metrics;

    metrics.push_back({0, 2});
    metrics.push_back({1, 3});
    metrics.push_back({2, 3});
    metrics.push_back({3, 3});
    metrics.push_back({4, 3});
    metrics.push_back({5, 3});
    metrics.push_back({6, 2});
    metrics.push_back({7, 1});

    std::size_t total_degree = 0;

    for (std::size_t i = 0; i < metrics.size(); ++i)
    {
        const NodeMetric& node = metrics.at(i);

        total_degree += node.degree;

        std::cout << "Node "
                  << node.id
                  << " | Degree: "
                  << node.degree << '\n';
    }

    std::cout << "Total degree: "
              << total_degree << '\n';


    // =========================================================
    // EXPERIMENT 11: ARRAY CLEAR
    // =========================================================

    std::cout << "\n=== DYNAMIC ARRAY: CLEAR ===\n";

    integers.clear();

    std::cout << "Empty after clear: "
              << integers.empty() << '\n';

    std::cout << "Size after clear: "
              << integers.size() << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}