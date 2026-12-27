#include <algorithm>
#include <iostream>
#include <vector>

int main()
{
    // =========================================================
    // EXPERIMENT 1: MUTABLE VALUE CAPTURE
    // =========================================================

    std::cout << "\n=== MUTABLE VALUE CAPTURE ===\n";

    int counter = 0;

    auto increment = [counter]() mutable
    {
        return ++counter;
    };

    std::cout << "First call: " << increment() << '\n';
    std::cout << "Second call: " << increment() << '\n';
    std::cout << "Third call: " << increment() << '\n';

    std::cout << "Original counter: " << counter << '\n';


    // =========================================================
    // EXPERIMENT 2: MUTABLE VS REFERENCE CAPTURE
    // =========================================================

    std::cout << "\n=== MUTABLE VS REFERENCE CAPTURE ===\n";

    int original_value = 10;

    auto mutable_lambda = [original_value]() mutable
    {
        return ++original_value;
    };

    auto reference_lambda = [&original_value]()
    {
        return ++original_value;
    };

    std::cout << "Mutable lambda: "
              << mutable_lambda() << '\n';

    std::cout << "Mutable lambda: "
              << mutable_lambda() << '\n';

    std::cout << "Reference lambda: "
              << reference_lambda() << '\n';

    std::cout << "Reference lambda: "
              << reference_lambda() << '\n';

    std::cout << "Original value: "
              << original_value << '\n';


    // =========================================================
    // EXPERIMENT 3: STATEFUL ID GENERATOR
    // =========================================================

    std::cout << "\n=== STATEFUL ID GENERATOR ===\n";

    int starting_id = 100;

    auto generate_id = [starting_id]() mutable
    {
        return starting_id++;
    };

    for (int i = 0; i < 4; ++i)
    {
        std::cout << "Generated ID: "
                  << generate_id() << '\n';
    }

    std::cout << "Original starting ID: "
              << starting_id << '\n';


    // =========================================================
    // EXPERIMENT 4: COPYING A MUTABLE CLOSURE
    // =========================================================

    std::cout << "\n=== COPYING A MUTABLE CLOSURE ===\n";

    int initial_value = 10;

    auto first = [initial_value]() mutable
    {
        return ++initial_value;
    };

    auto second = first;

    std::cout << "First object: " << first() << '\n';
    std::cout << "First object: " << first() << '\n';

    std::cout << "Second object: " << second() << '\n';
    std::cout << "Second object: " << second() << '\n';


    // =========================================================
    // EXPERIMENT 5: MUTABLE LAMBDA WITH FOR_EACH
    // =========================================================

    std::cout << "\n=== MUTABLE LAMBDA WITH FOR_EACH ===\n";

    std::vector<int> values{10, 20, 30, 40, 50};

    int total = 0;

    std::for_each(
        values.begin(),
        values.end(),
        [total](int value) mutable
        {
            total += value;

            std::cout << "Running total: "
                      << total << '\n';
        }
    );

    std::cout << "Original total: "
              << total << '\n';


    // =========================================================
    // EXPERIMENT 6: GRAPHFORGE NODE PROCESSOR
    // =========================================================

    std::cout << "\n=== GRAPHFORGE NODE PROCESSOR ===\n";

    std::vector<int> degrees{1, 4, 2, 7, 3, 5, 0, 6};

    int minimum_degree = 3;

    auto process_node = [minimum_degree, node_id = 0](int degree) mutable
    {
        ++node_id;

        bool qualifies = degree >= minimum_degree;

        std::cout << "Node ID: "
                  << node_id
                  << " | Degree: "
                  << degree
                  << " | Qualifies: "
                  << std::boolalpha
                  << qualifies << '\n';

        return qualifies;
    };

    int qualifying_nodes = std::count_if(
        degrees.begin(),
        degrees.end(),
        process_node
    );

    std::cout << "Qualifying nodes: "
              << qualifying_nodes << '\n';


    // =========================================================
    // EXPERIMENT 7: REFERENCE CAPTURE DOES NOT NEED MUTABLE
    // =========================================================

    std::cout << "\n=== REFERENCE CAPTURE WITHOUT MUTABLE ===\n";

    int shared_counter = 0;

    auto increment_shared = [&shared_counter]()
    {
        ++shared_counter;
    };

    increment_shared();
    increment_shared();
    increment_shared();

    std::cout << "Shared counter: "
              << shared_counter << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}