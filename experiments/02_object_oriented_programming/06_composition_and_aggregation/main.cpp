#include <iostream>


// ==========================================
// Component Class
// ==========================================

class GraphStorage {

public:

    GraphStorage() {

        std::cout << "GraphStorage constructed\n";
    }

    ~GraphStorage() {

        std::cout << "GraphStorage destroyed\n";
    }

    void load() {

        std::cout << "Graph storage loaded\n";
    }

};


// ==========================================
// Composition
// ==========================================

class GraphEngine {

private:

    GraphStorage storage_;

public:

    GraphEngine() {

        std::cout << "GraphEngine constructed\n";
    }

    ~GraphEngine() {

        std::cout << "GraphEngine destroyed\n";
    }

    void initialize() {

        storage_.load();
    }

};


// ==========================================
// Aggregation
// ==========================================

class GraphMonitor {

public:

    GraphMonitor() {

        std::cout << "GraphMonitor constructed\n";
    }

    ~GraphMonitor() {

        std::cout << "GraphMonitor destroyed\n";
    }

    void inspect() const {

        std::cout << "Graph being monitored\n";
    }

};


class GraphController {

private:

    // Non-owning pointer.
    GraphMonitor* monitor_;

public:

    explicit GraphController(GraphMonitor* monitor)
        : monitor_(monitor)
    {
        std::cout << "GraphController constructed\n";
    }

    ~GraphController() {

        std::cout << "GraphController destroyed\n";
    }

    void monitor_graph() const {

        if (monitor_ != nullptr) {

            monitor_->inspect();
        }
    }

};


// ==========================================
// Main
// ==========================================

int main() {

    // ==========================================
    // 1. Composition
    // ==========================================

    std::cout << "=== Composition ===\n";

    {

        GraphEngine engine;

        engine.initialize();

        std::cout << "Leaving GraphEngine scope\n";
    }


    // ==========================================
    // 2. Aggregation
    // ==========================================

    std::cout << "\n=== Aggregation ===\n";

    {

        GraphMonitor monitor;

        GraphController controller(&monitor);

        controller.monitor_graph();

        std::cout << "Leaving GraphController scope\n";
    }


    std::cout << "\n=== Program Finished ===\n";

    return 0;
}