#include <cstdint>
#include <cstddef>
#include <iostream>
#include <utility>
#include <limits>

int main() {

    // 1. Fundamental data types

    int age = 28;
    double temperature = 25.5;
    float voltage = 3.3f;
    char grade = 'A';
    bool is_active = true;

    std::cout << "=== Fundamental Types ===\n";

    std::cout << "Age: " << age << '\n';
    std::cout << "Temperature: " << temperature << '\n';
    std::cout << "Voltage: " << voltage << '\n';
    std::cout << "Grade: " << grade << '\n';
    std::cout << "Active: " << std::boolalpha << is_active << '\n';


    // 2. Fixed-width integer types

    std::int32_t signed_number = -100;
    std::uint32_t unsigned_number = 100;
    std::uint64_t large_number = 1000000;

    std::cout << "\n=== Fixed-Width Integers ===\n";

    std::cout << "Signed: " << signed_number << '\n';
    std::cout << "Unsigned: " << unsigned_number << '\n';
    std::cout << "Large: " << large_number << '\n';


    // 3. Type aliases

    using Vertex = std::uint32_t;
    using Edge = std::pair<Vertex, Vertex>;

    Vertex source = 0;
    Vertex destination = 5;

    Edge edge{source, destination};

    std::cout << "\n=== Graph Types ===\n";

    std::cout << "Source vertex: " << edge.first << '\n';
    std::cout << "Destination vertex: " << edge.second << '\n';


    // 4. Memory footprint

    std::cout << "\n=== Memory Footprint ===\n";

    std::cout << "int: " << sizeof(int) << " bytes\n";
    std::cout << "float: " << sizeof(float) << " bytes\n";
    std::cout << "double: " << sizeof(double) << " bytes\n";
    std::cout << "Vertex: " << sizeof(Vertex) << " bytes\n";
    std::cout << "Edge: " << sizeof(Edge) << " bytes\n";


    // 5. Integer limits

    std::cout << "\n=== Integer Limits ===\n";

    std::cout << "int32 minimum: "
              << std::numeric_limits<std::int32_t>::min() << '\n';

    std::cout << "int32 maximum: "
              << std::numeric_limits<std::int32_t>::max() << '\n';

    std::cout << "uint32 maximum: "
              << std::numeric_limits<std::uint32_t>::max() << '\n';

    return 0;
}
