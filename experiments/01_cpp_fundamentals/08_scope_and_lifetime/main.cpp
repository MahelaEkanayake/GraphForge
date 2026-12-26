#include <iostream>
#include <vector>

// Namespace-scope variable.
// Has static storage duration.

int global_counter = 100;


// Function declarations

int normal_counter();

int persistent_counter();

void demonstrate_vector_lifetime();

int create_safe_value();


int main() {

    // ==========================================
    // 1. Namespace Scope
    // ==========================================

    std::cout << "=== Namespace Scope ===\n";

    std::cout << "Global counter: "
              << global_counter << '\n';


    // ==========================================
    // 2. Block Scope
    // ==========================================

    std::cout << "\n=== Block Scope ===\n";

    int outer_value = 100;

    std::cout << "Outer: " << outer_value << '\n';

    {
        int inner_value = 200;

        std::cout << "Inner: " << inner_value << '\n';
        std::cout << "Outer inside block: "
                  << outer_value << '\n';
    }

    std::cout << "Outer after block: "
              << outer_value << '\n';


    // ==========================================
    // 3. Automatic Variables
    // ==========================================

    std::cout << "\n=== Automatic Storage ===\n";

    int first = normal_counter();
    int second = normal_counter();
    int third = normal_counter();

    std::cout << first << " "
              << second << " "
              << third << '\n';


    // ==========================================
    // 4. Static Local Variables
    // ==========================================

    std::cout << "\n=== Static Storage ===\n";

    std::cout << persistent_counter() << '\n';
    std::cout << persistent_counter() << '\n';
    std::cout << persistent_counter() << '\n';


    // ==========================================
    // 5. Function Return By Value
    // ==========================================

    std::cout << "\n=== Return By Value ===\n";

    int safe_value = create_safe_value();

    std::cout << "Returned value: "
              << safe_value << '\n';


    // ==========================================
    // 6. Namespace Variable Modification
    // ==========================================

    std::cout << "\n=== Global State ===\n";

    ++global_counter;

    std::cout << "Modified global counter: "
              << global_counter << '\n';


    // ==========================================
    // 7. Vector Lifetime
    // ==========================================

    std::cout << "\n=== Vector Lifetime ===\n";

    demonstrate_vector_lifetime();


    std::cout << "\nMain function finished\n";

    return 0;
}


// ==========================================
// Function Definitions
// ==========================================

int normal_counter() {

    int count = 0;

    return ++count;
}


int persistent_counter() {

    static int count = 0;

    return ++count;
}


void demonstrate_vector_lifetime() {

    std::vector<int> values{
        10, 20, 30, 40, 50
    };

    std::cout << "Vector size: "
              << values.size() << '\n';

    std::cout << "Vector capacity: "
              << values.capacity() << '\n';

    std::cout << "Vector contents: ";

    for (const auto value : values) {
        std::cout << value << " ";
    }

    std::cout << '\n';

    std::cout << "Leaving vector function...\n";
}


int create_safe_value() {

    int local_value = 500;

    return local_value;
}