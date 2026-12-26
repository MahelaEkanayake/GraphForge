#include <iostream>
#include <string>

// ============================================================
// Tracked Object
// ============================================================

class TrackedObject
{
private:
    std::string name_;

public:
    explicit TrackedObject(const std::string& name)
        : name_(name)
    {
        std::cout << "[CONSTRUCTOR] "
                  << name_ << '\n';
    }

    ~TrackedObject()
    {
        std::cout << "[DESTRUCTOR] "
                  << name_ << '\n';
    }

    void inspect() const
    {
        std::cout << "[INSPECT] "
                  << name_ << " is alive\n";
    }
};


// ============================================================
// Static Storage Duration
// ============================================================

// Constructed before main() begins.
// Destroyed when the program terminates.

TrackedObject global_object("Global object");


// ============================================================
// Main
// ============================================================

int main()
{
    std::cout << "\n=== Main Function Begins ===\n";


    // --------------------------------------------------------
    // 1. Automatic Storage Duration
    // --------------------------------------------------------

    std::cout << "\n=== Automatic Object ===\n";

    TrackedObject automatic_object("Automatic object");

    automatic_object.inspect();


    // --------------------------------------------------------
    // 2. Nested Scope
    // --------------------------------------------------------

    std::cout << "\n=== Nested Scope ===\n";

    {
        TrackedObject nested_object("Nested object");

        nested_object.inspect();

        std::cout << "Leaving nested scope\n";
    }

    std::cout << "Nested scope has ended\n";


    // --------------------------------------------------------
    // 3. Dynamic Storage Duration
    // --------------------------------------------------------

    std::cout << "\n=== Dynamic Object ===\n";

    TrackedObject* dynamic_object = nullptr;

    {
        TrackedObject* temporary_pointer =
            new TrackedObject("Dynamic object");

        dynamic_object = temporary_pointer;
    }

    std::cout << "Temporary pointer scope has ended\n";

    // The dynamic object is still alive.
    dynamic_object->inspect();

    std::cout << "Destroying dynamic object manually\n";

    delete dynamic_object;

    dynamic_object = nullptr;


    // --------------------------------------------------------
    // 4. Program Termination
    // --------------------------------------------------------

    std::cout << "\n=== Main Function Ending ===\n";

    return 0;
}