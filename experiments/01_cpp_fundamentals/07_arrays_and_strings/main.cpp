#include <array>
#include <cstddef>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

// ==========================================
// Function Declarations
// ==========================================

void print_c_array(const int* data, std::size_t size);

void print_vector(const std::vector<int>& values);

void print_text(std::string_view text);


// ==========================================
// Main Function
// ==========================================

int main() {

    // ==========================================
    // 1. C-Style Arrays
    // ==========================================

    std::cout << "=== C-Style Arrays ===\n";

    int vertices[5] = {10, 20, 30, 40, 50};

    std::cout << "First element: " << vertices[0] << '\n';
    std::cout << "Last element: " << vertices[4] << '\n';

    vertices[0] = 100;

    std::cout << "Modified first element: "
              << vertices[0] << '\n';

    const std::size_t array_size =
        sizeof(vertices) / sizeof(vertices[0]);

    std::cout << "Array size: " << array_size << '\n';

    print_c_array(vertices, array_size);


    // ==========================================
    // 2. std::array
    // ==========================================

    std::cout << "\n=== std::array ===\n";

    std::array<int, 5> fixed_values{
        10, 20, 30, 40, 50
    };

    std::cout << "Array size: "
              << fixed_values.size() << '\n';

    std::cout << "Element at index 2: "
              << fixed_values.at(2) << '\n';

    for (const auto value : fixed_values) {
        std::cout << value << " ";
    }

    std::cout << '\n';


    // ==========================================
    // 3. std::vector
    // ==========================================

    std::cout << "\n=== std::vector ===\n";

    std::vector<int> dynamic_values{
        10, 20, 30
    };

    std::cout << "Initial size: "
              << dynamic_values.size() << '\n';

    dynamic_values.push_back(40);
    dynamic_values.push_back(50);

    std::cout << "After insertion: ";

    print_vector(dynamic_values);

    std::cout << "Size: "
              << dynamic_values.size() << '\n';

    std::cout << "Capacity: "
              << dynamic_values.capacity() << '\n';

    dynamic_values.pop_back();

    std::cout << "After removal: ";

    print_vector(dynamic_values);


    // ==========================================
    // 4. C-Style Strings
    // ==========================================

    std::cout << "\n=== C-Style Strings ===\n";

    char message[] = "GraphForge";

    std::cout << "Message: " << message << '\n';

    std::cout << "Array size including null terminator: "
              << sizeof(message) << '\n';


    // ==========================================
    // 5. std::string
    // ==========================================

    std::cout << "\n=== std::string ===\n";

    std::string project_name = "GraphForge";

    project_name += " Engine";

    std::cout << "Name: " << project_name << '\n';

    std::cout << "Length: "
              << project_name.size() << '\n';


    // ==========================================
    // 6. std::string_view
    // ==========================================

    std::cout << "\n=== std::string_view ===\n";

    std::string_view description =
        "High Performance Graph Processing";

    print_text(description);

    print_text(project_name);

    return 0;
}


// ==========================================
// Function Definitions
// ==========================================

void print_c_array(
    const int* data,
    std::size_t size
) {

    for (std::size_t i = 0; i < size; ++i) {
        std::cout << data[i] << " ";
    }

    std::cout << '\n';
}


void print_vector(const std::vector<int>& values) {

    for (const auto value : values) {
        std::cout << value << " ";
    }

    std::cout << '\n';
}


void print_text(std::string_view text) {

    std::cout << text << '\n';
}