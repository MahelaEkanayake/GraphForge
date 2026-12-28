#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

// ============================================================
// 1. VALUE CATEGORY INSPECTION THROUGH OVERLOAD RESOLUTION
// ============================================================

void inspect(int& value)
{
    std::cout << "Lvalue expression: "
              << value << '\n';
}

void inspect(const int& value)
{
    std::cout << "Const lvalue expression: "
              << value << '\n';
}

void inspect(int&& value)
{
    std::cout << "Rvalue expression: "
              << value << '\n';
}


// ============================================================
// 2. STRING VALUE CATEGORY INSPECTION
// ============================================================

void inspect_string(std::string& value)
{
    std::cout << "String lvalue: "
              << value << '\n';
}

void inspect_string(const std::string& value)
{
    std::cout << "String const lvalue: "
              << value << '\n';
}

void inspect_string(std::string&& value)
{
    std::cout << "String rvalue expression: "
              << value << '\n';
}


// ============================================================
// 3. FUNCTION RETURNING A PRVALUE
// ============================================================

int return_prvalue()
{
    return 100;
}


// ============================================================
// 4. FUNCTION RETURNING AN LVALUE
// ============================================================

int& return_lvalue(int& value)
{
    return value;
}


// ============================================================
// 5. FUNCTION RETURNING AN XVALUE
// ============================================================

int&& return_xvalue(int& value)
{
    return std::move(value);
}


// ============================================================
// 6. DECLTYPE VALUE CATEGORY INSPECTION
// ============================================================

void inspect_decltype()
{
    int number = 10;

    using DeclaredType = decltype(number);

    using LvalueType = decltype((number));

    using XvalueType = decltype((std::move(number)));

    using PrvalueType = decltype((42));


    std::cout
        << "decltype(number) is int: "
        << std::is_same_v<DeclaredType, int>
        << '\n';

    std::cout
        << "decltype((number)) is int&: "
        << std::is_same_v<LvalueType, int&>
        << '\n';

    std::cout
        << "decltype((move(number))) is int&&: "
        << std::is_same_v<XvalueType, int&&>
        << '\n';

    std::cout
        << "decltype((42)) is int: "
        << std::is_same_v<PrvalueType, int>
        << '\n';
}


// ============================================================
// 7. MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: BASIC VALUE CATEGORIES
    // --------------------------------------------------------

    std::cout << "=== BASIC VALUE CATEGORIES ===\n";

    int number = 10;

    const int constant_number = 20;

    inspect(number);

    inspect(constant_number);

    inspect(30);

    inspect(10 + 20);

    inspect(std::move(number));


    // --------------------------------------------------------
    // TEST 2: NAMED RVALUE REFERENCES
    // --------------------------------------------------------

    std::cout << "\n=== NAMED RVALUE REFERENCES ===\n";

    int value = 50;

    int&& reference = std::move(value);

    std::cout
        << "Calling inspect(reference):\n";

    inspect(reference);

    std::cout
        << "Calling inspect(move(reference)):\n";

    inspect(std::move(reference));


    // --------------------------------------------------------
    // TEST 3: CONST RVALUE
    // --------------------------------------------------------

    std::cout << "\n=== CONST RVALUE ===\n";

    const int constant_value = 70;

    inspect(std::move(constant_value));


    // --------------------------------------------------------
    // TEST 4: STRING VALUE CATEGORIES
    // --------------------------------------------------------

    std::cout << "\n=== STRING VALUE CATEGORIES ===\n";

    std::string message = "GraphForge";

    inspect_string(message);

    inspect_string(
        std::string{"Temporary Graph"}
    );

    inspect_string(std::move(message));


    // std::move alone does not modify the source object.

    std::cout
        << "Original message after std::move expression: "
        << message << '\n';


    // --------------------------------------------------------
    // TEST 5: FUNCTION RETURN VALUE CATEGORIES
    // --------------------------------------------------------

    std::cout << "\n=== FUNCTION RETURN VALUE CATEGORIES ===\n";

    int returned_value = 200;

    inspect(return_prvalue());

    inspect(return_lvalue(returned_value));

    inspect(return_xvalue(returned_value));


    // --------------------------------------------------------
    // TEST 6: DECLTYPE INSPECTION
    // --------------------------------------------------------

    std::cout << "\n=== DECLTYPE VALUE CATEGORY INSPECTION ===\n";

    inspect_decltype();


    // --------------------------------------------------------
    // TEST 7: OBJECT IDENTITY AND ADDRESS
    // --------------------------------------------------------

    std::cout << "\n=== OBJECT IDENTITY ===\n";

    int original = 500;

    int& original_reference = original;

    int&& original_rvalue_reference = std::move(original);

    std::cout
        << "Original address: "
        << static_cast<const void*>(&original)
        << '\n';

    std::cout
        << "Lvalue reference address: "
        << static_cast<const void*>(&original_reference)
        << '\n';

    std::cout
        << "Rvalue reference address: "
        << static_cast<const void*>(&original_rvalue_reference)
        << '\n';

    std::cout
        << "Original value: "
        << original << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}