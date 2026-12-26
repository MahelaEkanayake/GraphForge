#include <cstddef>
#include <iostream>

// ==========================================
// Function Declarations
// ==========================================

int add(int a, int b);

double calculate_average(double total, int count);

bool is_valid_vertex(std::size_t vertex, std::size_t vertex_count);

void print_graph_status();

void modify_value(int value);

int calculate(int a, int b);

double calculate(double a, double b);

int factorial(int n);


// ==========================================
// Main Function
// ==========================================

int main() {

    // 1. Function with integer return

    std::cout << "=== Integer Return ===\n";

    std::cout << "Addition: " << add(10, 20) << '\n';


    // 2. Function with floating-point return

    std::cout << "\n=== Double Return ===\n";

    std::cout << "Average: "
              << calculate_average(100.0, 5) << '\n';


    // 3. Function with Boolean return

    std::cout << "\n=== Boolean Return ===\n";

    std::cout << std::boolalpha;

    std::cout << "Vertex 5 valid: "
              << is_valid_vertex(5, 10) << '\n';

    std::cout << "Vertex 15 valid: "
              << is_valid_vertex(15, 10) << '\n';


    // 4. Void function

    std::cout << "\n=== Void Function ===\n";

    print_graph_status();


    // 5. Pass by value

    std::cout << "\n=== Pass By Value ===\n";

    int number = 10;

    modify_value(number);

    std::cout << "Original value: " << number << '\n';


    // 6. Function overloading

    std::cout << "\n=== Function Overloading ===\n";

    std::cout << "Integer calculation: "
              << calculate(10, 20) << '\n';

    std::cout << "Double calculation: "
              << calculate(10.5, 20.5) << '\n';


    // 7. Recursion

    std::cout << "\n=== Recursion ===\n";

    std::cout << "Factorial of 5: "
              << factorial(5) << '\n';

    return 0;
}


// ==========================================
// Function Definitions
// ==========================================

int add(int a, int b) {

    return a + b;
}


double calculate_average(double total, int count) {

    if (count <= 0) {
        return 0.0;
    }

    return total / count;
}


bool is_valid_vertex(
    std::size_t vertex,
    std::size_t vertex_count
) {

    return vertex < vertex_count;
}


void print_graph_status() {

    std::cout << "GraphForge initialized successfully\n";
}


void modify_value(int value) {

    value = 100;

    std::cout << "Modified local copy: " << value << '\n';
}


int calculate(int a, int b) {

    return a + b;
}


double calculate(double a, double b) {

    return a + b;
}


int factorial(int n) {

    if (n <= 1) {
        return 1;
    }

    return n * factorial(n - 1);
}