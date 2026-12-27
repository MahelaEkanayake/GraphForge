#include <iostream>
#include <string>
#include <vector>
#include <cstddef>
#include <type_traits>

// =============================================================
// GRAPHFORGE NODE METRIC
// =============================================================

struct NodeMetric
{
    std::size_t id;
    std::size_t degree;
};


// =============================================================
// PRIMARY TEMPLATE: GENERIC FORMATTER
// =============================================================

template <typename T>
class Formatter
{
public:

    static void print(const T& value)
    {
        std::cout << "Generic value: "
                  << value << '\n';
    }
};


// =============================================================
// FULL SPECIALIZATION: BOOL
// =============================================================

template <>
class Formatter<bool>
{
public:

    static void print(bool value)
    {
        std::cout << "Boolean value: "
                  << std::boolalpha
                  << value << '\n';
    }
};


// =============================================================
// FULL SPECIALIZATION: STRING
// =============================================================

template <>
class Formatter<std::string>
{
public:

    static void print(const std::string& value)
    {
        std::cout << "String value: ["
                  << value << "]\n";
    }
};


// =============================================================
// PARTIAL SPECIALIZATION: VECTOR
// =============================================================

template <typename T, typename Allocator>
class Formatter<std::vector<T, Allocator>>
{
public:

    static void print(const std::vector<T, Allocator>& values)
    {
        std::cout << "Vector values: ";

        for (const auto& value : values)
        {
            std::cout << value << ' ';
        }

        std::cout << '\n';
    }
};


// =============================================================
// FULL SPECIALIZATION: GRAPHFORGE NODE METRIC
// =============================================================

template <>
class Formatter<NodeMetric>
{
public:

    static void print(const NodeMetric& node)
    {
        std::cout << "Node ID: "
                  << node.id
                  << " | Degree: "
                  << node.degree << '\n';
    }
};


// =============================================================
// PRIMARY TEMPLATE: TYPE INFORMATION
// =============================================================

template <typename T>
class TypeInfo
{
public:

    static void print()
    {
        std::cout << "Ordinary type\n";
    }
};


// =============================================================
// PARTIAL SPECIALIZATION: POINTER
// =============================================================

template <typename T>
class TypeInfo<T*>
{
public:

    static void print()
    {
        std::cout << "Pointer to mutable type\n";
    }
};


// =============================================================
// PARTIAL SPECIALIZATION: POINTER TO CONST
// =============================================================

template <typename T>
class TypeInfo<const T*>
{
public:

    static void print()
    {
        std::cout << "Pointer to const type\n";
    }
};


// =============================================================
// FUNCTION TEMPLATE: PRIMARY IMPLEMENTATION
// =============================================================

template <typename T>
void display_value(T value)
{
    std::cout << "Ordinary value: "
              << value << '\n';
}


// =============================================================
// FUNCTION TEMPLATE OVERLOAD: POINTER
// =============================================================

template <typename T>
void display_value(T* pointer)
{
    std::cout << "Pointer value: ";

    if (pointer != nullptr)
    {
        std::cout << *pointer;
    }
    else
    {
        std::cout << "null";
    }

    std::cout << '\n';
}


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // EXPERIMENT 1: PRIMARY TEMPLATE
    // =========================================================

    std::cout << "\n=== PRIMARY TEMPLATE ===\n";

    Formatter<int>::print(100);

    Formatter<double>::print(3.14159);


    // =========================================================
    // EXPERIMENT 2: FULL SPECIALIZATION
    // =========================================================

    std::cout << "\n=== FULL SPECIALIZATION ===\n";

    Formatter<bool>::print(true);

    Formatter<bool>::print(false);

    Formatter<std::string>::print("GraphForge");


    // =========================================================
    // EXPERIMENT 3: PARTIAL SPECIALIZATION
    // =========================================================

    std::cout << "\n=== PARTIAL SPECIALIZATION ===\n";

    const std::vector<int> degrees{
        2, 3, 3, 3, 3, 3, 2, 1
    };

    const std::vector<double> weights{
        0.5, 1.2, 0.8, 2.0
    };

    Formatter<std::vector<int>>::print(degrees);

    Formatter<std::vector<double>>::print(weights);


    // =========================================================
    // EXPERIMENT 4: POINTER SPECIALIZATION
    // =========================================================

    std::cout << "\n=== POINTER SPECIALIZATION ===\n";

    TypeInfo<int>::print();

    TypeInfo<int*>::print();

    TypeInfo<const int*>::print();


    // =========================================================
    // EXPERIMENT 5: SPECIALIZATION TYPE CHECKS
    // =========================================================

    std::cout << "\n=== SPECIALIZATION TYPE CHECKS ===\n";

    static_assert(
        std::is_same_v<
            Formatter<int>,
            Formatter<int>
        >
    );

    static_assert(
        !std::is_same_v<
            Formatter<int>,
            Formatter<double>
        >
    );

    std::cout << std::boolalpha;

    std::cout << "Formatter<int> differs from Formatter<double>: "
              << !std::is_same_v<
                     Formatter<int>,
                     Formatter<double>
                 >
              << '\n';


    // =========================================================
    // EXPERIMENT 6: GRAPHFORGE FULL SPECIALIZATION
    // =========================================================

    std::cout << "\n=== GRAPHFORGE NODE METRIC SPECIALIZATION ===\n";

    const NodeMetric node{5, 7};

    Formatter<NodeMetric>::print(node);


    // =========================================================
    // EXPERIMENT 7: FUNCTION TEMPLATE OVERLOADING
    // =========================================================

    std::cout << "\n=== FUNCTION TEMPLATE OVERLOADING ===\n";

    int value = 42;

    display_value(value);

    display_value(&value);

    int* null_pointer = nullptr;

    display_value(null_pointer);


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}