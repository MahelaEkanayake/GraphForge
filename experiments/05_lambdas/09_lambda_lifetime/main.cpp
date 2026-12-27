#include <algorithm>
#include <iostream>
#include <memory>
#include <vector>

// =============================================================
// EXPERIMENT SUPPORT: GRAPH CONFIGURATION
// =============================================================

class GraphConfig
{
private:
    int minimum_degree;

public:
    explicit GraphConfig(int minimum)
        : minimum_degree(minimum)
    {
    }

    void set_minimum_degree(int minimum)
    {
        minimum_degree = minimum;
    }

    auto make_pointer_checker() const
    {
        return [this](int degree)
        {
            return degree >= minimum_degree;
        };
    }

    auto make_copy_checker() const
    {
        return [*this](int degree)
        {
            return degree >= minimum_degree;
        };
    }
};


// =============================================================
// FUNCTION: SAFE VALUE-CAPTURING LAMBDA
// =============================================================

auto create_value_reader()
{
    int local_value = 42;

    return [local_value]()
    {
        return local_value;
    };
}


// =============================================================
// FUNCTION: SHARED OWNERSHIP CAPTURE
// =============================================================

auto create_shared_reader(std::weak_ptr<int>& observer)
{
    auto data = std::make_shared<int>(64);

    observer = data;

    return [data]()
    {
        return *data;
    };
}


int main()
{
    // =========================================================
    // EXPERIMENT 1: RETURNED LAMBDA WITH VALUE CAPTURE
    // =========================================================

    std::cout << "\n=== RETURNED LAMBDA: VALUE CAPTURE ===\n";

    auto value_reader = create_value_reader();

    std::cout << "Captured value: "
              << value_reader() << '\n';


    // =========================================================
    // EXPERIMENT 2: SAFE REFERENCE CAPTURE
    // =========================================================

    std::cout << "\n=== SAFE REFERENCE CAPTURE ===\n";

    int threshold = 10;

    auto reference_checker = [&threshold](int value)
    {
        return value >= threshold;
    };

    std::cout << std::boolalpha;

    std::cout << "Value 15 qualifies: "
              << reference_checker(15) << '\n';

    threshold = 20;

    std::cout << "Value 15 after threshold change: "
              << reference_checker(15) << '\n';


    // =========================================================
    // EXPERIMENT 3: POINTER CAPTURE AND OWNERSHIP
    // =========================================================

    std::cout << "\n=== POINTER CAPTURE AND OWNERSHIP ===\n";

    int external_value = 100;

    int* pointer = &external_value;

    auto pointer_reader = [pointer]()
    {
        return *pointer;
    };

    std::cout << "Captured pointer value: "
              << pointer_reader() << '\n';

    std::cout << "Note: Capturing a pointer by value "
              << "does not own its target.\n";


    // =========================================================
    // EXPERIMENT 4: SHARED_PTR CAPTURE
    // =========================================================

    std::cout << "\n=== SHARED_PTR CAPTURE ===\n";

    std::weak_ptr<int> shared_observer;

    {
        auto shared_reader = create_shared_reader(
            shared_observer
        );

        std::cout << "Reader value: "
                  << shared_reader() << '\n';

        std::cout << "Object expired while reader exists: "
                  << shared_observer.expired() << '\n';
    }

    std::cout << "Object expired after reader destruction: "
              << shared_observer.expired() << '\n';


    // =========================================================
    // EXPERIMENT 5: WEAK_PTR CAPTURE
    // =========================================================

    std::cout << "\n=== WEAK_PTR CAPTURE ===\n";

    auto owner = std::make_shared<int>(84);

    std::weak_ptr<int> observer = owner;

    auto weak_reader = [observer]()
    {
        if (auto data = observer.lock())
        {
            return *data;
        }

        return -1;
    };

    std::cout << "Value while owner exists: "
              << weak_reader() << '\n';

    owner.reset();

    std::cout << "Value after owner destruction: "
              << weak_reader() << '\n';


    // =========================================================
    // EXPERIMENT 6: COPYING THE ENCLOSING OBJECT
    // =========================================================

    std::cout << "\n=== COPY CAPTURE: THIS OBJECT ===\n";

    auto copied_config_checker = []()
    {
        GraphConfig config(5);

        return config.make_copy_checker();
    }();

    std::cout << "Copied config, degree 7: "
              << copied_config_checker(7) << '\n';

    std::cout << "Copied config, degree 3: "
              << copied_config_checker(3) << '\n';


    // =========================================================
    // EXPERIMENT 7: THIS POINTER WHILE OBJECT IS ALIVE
    // =========================================================

    std::cout << "\n=== THIS POINTER: OBJECT ALIVE ===\n";

    GraphConfig config(4);

    auto pointer_checker = config.make_pointer_checker();

    std::cout << "Degree 5 qualifies: "
              << pointer_checker(5) << '\n';

    config.set_minimum_degree(8);

    std::cout << "Degree 5 after config change: "
              << pointer_checker(5) << '\n';


    // =========================================================
    // EXPERIMENT 8: GRAPHFORGE SYNCHRONOUS PROCESSING
    // =========================================================

    std::cout << "\n=== GRAPHFORGE: SYNCHRONOUS PROCESSING ===\n";

    std::vector<int> degrees{1, 4, 2, 7, 3, 5, 0, 6};

    int processed_nodes = 0;

    auto process_node = [&processed_nodes](int degree)
    {
        ++processed_nodes;

        return degree >= 3;
    };

    const auto qualifying_nodes = std::count_if(
        degrees.begin(),
        degrees.end(),
        process_node
    );

    std::cout << "Processed nodes: "
              << processed_nodes << '\n';

    std::cout << "Qualifying nodes: "
              << qualifying_nodes << '\n';


    // =========================================================
    // PROGRAM COMPLETED
    // =========================================================

    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}