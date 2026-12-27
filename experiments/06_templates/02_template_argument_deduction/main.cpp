#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

// =============================================================
// TEMPLATE 1: DEDUCTION BY VALUE
// =============================================================

template <typename T>
void inspect_by_value(T value)
{
    static_cast<void>(value);
    std::cout
        << "T is const: "
        << std::boolalpha
        << std::is_const_v<T>
        << '\n';
}


// =============================================================
// TEMPLATE 2: DEDUCTION BY NON-CONST LVALUE REFERENCE
// =============================================================

template <typename T>
void inspect_lvalue_reference(T& value)
{
    std::cout
        << "T is const: "
        << std::is_const_v<T>
        << '\n';

    static_cast<void>(value);
}


// =============================================================
// TEMPLATE 3: DEDUCTION BY CONST REFERENCE
// =============================================================

template <typename T>
void inspect_const_reference(const T& value)
{
    std::cout
        << "T is const: "
        << std::is_const_v<T>
        << '\n';

    static_cast<void>(value);
}


// =============================================================
// TEMPLATE 4: POINTER DEDUCTION
// =============================================================

template <typename T>
void inspect_pointer(T* pointer)
{
    std::cout
        << "Pointed-to T is const: "
        << std::is_const_v<T>
        << '\n';

    static_cast<void>(pointer);
}


// =============================================================
// TEMPLATE 5: FORWARDING REFERENCE
// =============================================================

template <typename T>
void inspect_forwarding_reference(T&& value)
{
    std::cout
        << "T is an lvalue reference: "
        << std::is_lvalue_reference_v<T>
        << '\n';

    static_cast<void>(value);
}


// =============================================================
// TEMPLATE 6: SAME TYPE PARAMETERS
// =============================================================

template <typename T>
T add_same_type(T a, T b)
{
    return a + b;
}


// =============================================================
// TEMPLATE 7: MULTIPLE TYPE DEDUCTION
// =============================================================

template <typename T, typename U>
auto add_different_types(T a, U b)
{
    return a + b;
}


// =============================================================
// TEMPLATE 8: RETURN-TYPE-ONLY TEMPLATE PARAMETER
// =============================================================

template <typename T>
T create_default_value()
{
    return T{};
}


// =============================================================
// GRAPHFORGE DATA STRUCTURES
// =============================================================

struct BasicNode
{
    int id;
    int degree;
};

struct WeightedNode
{
    int id;
    double weight;
};


// =============================================================
// TEMPLATE 9: GENERIC NODE DISPLAY
// =============================================================

template <typename T>
void display_node(const T& node)
{
    std::cout << "Node ID: "
              << node.id << '\n';
}


// =============================================================
// TEMPLATE 10: GENERIC VECTOR TOTAL
// =============================================================

template <typename T>
T calculate_total(const std::vector<T>& values)
{
    T total{};

    for (const T& value : values)
    {
        total += value;
    }

    return total;
}


// =============================================================
// MAIN
// =============================================================

int main()
{
    // =========================================================
    // EXPERIMENT 1: PASS-BY-VALUE DEDUCTION
    // =========================================================

    std::cout << "\n=== PASS-BY-VALUE DEDUCTION ===\n";

    int number = 10;
    const int constant_number = 20;

    std::cout << "Non-const argument:\n";
    inspect_by_value(number);

    std::cout << "Const argument:\n";
    inspect_by_value(constant_number);


    // =========================================================
    // EXPERIMENT 2: LVALUE REFERENCE DEDUCTION
    // =========================================================

    std::cout << "\n=== LVALUE REFERENCE DEDUCTION ===\n";

    std::cout << "Non-const argument:\n";
    inspect_lvalue_reference(number);

    std::cout << "Const argument:\n";
    inspect_lvalue_reference(constant_number);


    // =========================================================
    // EXPERIMENT 3: CONST REFERENCE DEDUCTION
    // =========================================================

    std::cout << "\n=== CONST REFERENCE DEDUCTION ===\n";

    std::cout << "Non-const argument:\n";
    inspect_const_reference(number);

    std::cout << "Const argument:\n";
    inspect_const_reference(constant_number);

    std::cout << "Temporary argument:\n";
    inspect_const_reference(100);


    // =========================================================
    // EXPERIMENT 4: POINTER DEDUCTION
    // =========================================================

    std::cout << "\n=== POINTER DEDUCTION ===\n";

    int* mutable_pointer = &number;

    const int* constant_pointer = &constant_number;

    std::cout << "Non-const pointer target:\n";
    inspect_pointer(mutable_pointer);

    std::cout << "Const pointer target:\n";
    inspect_pointer(constant_pointer);


    // =========================================================
    // EXPERIMENT 5: FORWARDING REFERENCE DEDUCTION
    // =========================================================

    std::cout << "\n=== FORWARDING REFERENCE DEDUCTION ===\n";

    std::cout << "Lvalue argument:\n";
    inspect_forwarding_reference(number);

    std::cout << "Rvalue argument:\n";
    inspect_forwarding_reference(100);


    // =========================================================
    // EXPERIMENT 6: SAME TYPE TEMPLATE PARAMETERS
    // =========================================================

    std::cout << "\n=== SAME TYPE TEMPLATE PARAMETERS ===\n";

    std::cout << "Integer addition: "
              << add_same_type(10, 20) << '\n';

    std::cout << "Explicit double addition: "
              << add_same_type<double>(10, 2.5) << '\n';


    // =========================================================
    // EXPERIMENT 7: MULTIPLE TYPE DEDUCTION
    // =========================================================

    std::cout << "\n=== MULTIPLE TYPE DEDUCTION ===\n";

    const auto mixed_result = add_different_types(10, 2.5);

    static_assert(
        std::is_same_v<decltype(mixed_result), const double>
    );

    std::cout << "Mixed addition: "
              << mixed_result << '\n';


    // =========================================================
    // EXPERIMENT 8: EXPLICIT RETURN-TYPE-ONLY DEDUCTION
    // =========================================================

    std::cout << "\n=== RETURN-TYPE-ONLY TEMPLATE ===\n";

    const auto default_integer = create_default_value<int>();

    const auto default_double = create_default_value<double>();

    std::cout << "Default integer: "
              << default_integer << '\n';

    std::cout << "Default double: "
              << default_double << '\n';


    // =========================================================
    // EXPERIMENT 9: GRAPHFORGE GENERIC NODE PROCESSING
    // =========================================================

    std::cout << "\n=== GRAPHFORGE GENERIC NODE PROCESSING ===\n";

    const BasicNode basic{1, 5};

    const WeightedNode weighted{2, 1.75};

    std::cout << "Basic node:\n";
    display_node(basic);

    std::cout << "Weighted node:\n";
    display_node(weighted);


    // =========================================================
    // EXPERIMENT 10: GRAPHFORGE GENERIC TOTAL
    // =========================================================

    std::cout << "\n=== GRAPHFORGE GENERIC VECTOR TOTAL ===\n";

    const std::vector<int> degrees{2, 3, 3, 3, 3, 3, 2, 1};

    const std::vector<double> weights{0.5, 1.2, 0.8, 2.0};

    std::cout << "Total degree: "
              << calculate_total(degrees) << '\n';

    std::cout << "Total weight: "
              << calculate_total(weights) << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}