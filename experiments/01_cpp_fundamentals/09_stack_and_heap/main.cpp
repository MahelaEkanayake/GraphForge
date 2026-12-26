#include <iostream>
#include <memory>
#include <vector>

int main() {

    // ==========================================
    // 1. Automatic Storage
    // ==========================================

    std::cout << "=== Automatic Storage ===\n";

    int stack_value = 100;

    std::cout << "Value: " << stack_value << '\n';
    std::cout << "Address: " << &stack_value << '\n';
    std::cout << "Size: " << sizeof(stack_value) << '\n';


    // ==========================================
    // 2. Dynamic Allocation
    // ==========================================

    std::cout << "\n=== Dynamic Allocation ===\n";

    int* pointer = new int(200);

    std::cout << "Value: " << *pointer << '\n';
    std::cout << "Pointer address: " << pointer << '\n';
    std::cout << "Pointer size: " << sizeof(pointer) << '\n';


    // ==========================================
    // 3. Releasing Dynamic Memory
    // ==========================================

    std::cout << "\n=== Memory Deallocation ===\n";

    delete pointer;

    pointer = nullptr;

    if (pointer == nullptr) {
        std::cout << "Memory released and pointer reset\n";
    }


    // ==========================================
    // 4. Dynamic Arrays
    // ==========================================

    std::cout << "\n=== Dynamic Arrays ===\n";

    int* values = new int[5]{
        10, 20, 30, 40, 50
    };

    for (int i = 0; i < 5; ++i) {
        std::cout << values[i] << " ";
    }

    std::cout << '\n';

    delete[] values;

    values = nullptr;


    // ==========================================
    // 5. std::vector
    // ==========================================

    std::cout << "\n=== std::vector ===\n";

    {
        std::vector<int> numbers{
            10, 20, 30, 40, 50
        };

        std::cout << "Vector size: "
                  << numbers.size() << '\n';

        std::cout << "Vector contents: ";

        for (const auto number : numbers) {
            std::cout << number << " ";
        }

        std::cout << '\n';

    } // Vector destroyed here.


    // ==========================================
    // 6. std::unique_ptr
    // ==========================================

    std::cout << "\n=== Unique Pointer ===\n";

    {
        std::unique_ptr<int> smart_pointer =
            std::make_unique<int>(500);

        std::cout << "Value: "
                  << *smart_pointer << '\n';

        std::cout << "Address: "
                  << smart_pointer.get() << '\n';

    } // Automatically destroyed here.


    std::cout << "Unique pointer scope ended\n";


    // ==========================================
    // 7. Ownership Transfer
    // ==========================================

    std::cout << "\n=== Ownership Transfer ===\n";

    auto first_owner = std::make_unique<int>(1000);

    auto second_owner = std::move(first_owner);

    std::cout << "First owner: "
              << (first_owner == nullptr) << '\n';

    std::cout << "Second owner value: "
              << *second_owner << '\n';

    return 0;
}