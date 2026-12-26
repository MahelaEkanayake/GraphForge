#include <array>
#include <cstddef>
#include <iostream>

int main() {

    std::cout << "=== 1. IF-ELSE ===\n";

    int degree = 10;

    if (degree == 0) {
        std::cout << "Isolated vertex\n";
    }
    else if (degree < 5) {
        std::cout << "Low-degree vertex\n";
    }
    else {
        std::cout << "High-degree vertex\n";
    }


    std::cout << "\n=== 2. SWITCH ===\n";

    int algorithm = 2;

    switch (algorithm) {
        case 1:
            std::cout << "BFS selected\n";
            break;

        case 2:
            std::cout << "PageRank selected\n";
            break;

        default:
            std::cout << "Unknown algorithm\n";
            break;
    }


    std::cout << "\n=== 3. FOR LOOP ===\n";

    for (int i = 0; i < 5; ++i) {
        std::cout << i << " ";
    }

    std::cout << '\n';


    std::cout << "\n=== 4. WHILE LOOP ===\n";

    int counter = 5;

    while (counter > 0) {
        std::cout << counter << " ";
        --counter;
    }

    std::cout << '\n';


    std::cout << "\n=== 5. DO-WHILE LOOP ===\n";

    int value = 0;

    do {
        std::cout << value << " ";
        ++value;
    }
    while (value < 5);

    std::cout << '\n';


    std::cout << "\n=== 6. RANGE-BASED LOOP ===\n";

    std::array<int, 5> values{10, 20, 30, 40, 50};

    for (const auto element : values) {
        std::cout << element << " ";
    }

    std::cout << '\n';


    std::cout << "\n=== 7. BREAK ===\n";

    for (int i = 0; i < 10; ++i) {

        if (i == 5) {
            break;
        }

        std::cout << i << " ";
    }

    std::cout << '\n';


    std::cout << "\n=== 8. CONTINUE ===\n";

    for (int i = 0; i < 10; ++i) {

        if (i % 2 == 0) {
            continue;
        }

        std::cout << i << " ";
    }

    std::cout << '\n';


    std::cout << "\n=== 9. GRAPH VISITED ARRAY ===\n";

    std::array<bool, 6> visited{
        true, false, true, false, false, true
    };

    for (std::size_t vertex = 0;
         vertex < visited.size();
         ++vertex) {

        if (visited[vertex]) {
            std::cout << "Vertex " << vertex << " visited\n";
        }
        else {
            std::cout << "Vertex " << vertex << " not visited\n";
        }
    }

    return 0;
}