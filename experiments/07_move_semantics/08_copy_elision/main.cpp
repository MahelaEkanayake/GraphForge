#include <iostream>
#include <string>
#include <utility>


// ============================================================
// 1. TRACE CLASS
// ============================================================

class Trace
{
private:

    std::string name_;

public:

    static inline int construction_count = 0;

    static inline int copy_count = 0;

    static inline int move_count = 0;

    static inline int destruction_count = 0;


    // --------------------------------------------------------
    // Ordinary constructor
    // --------------------------------------------------------

    explicit Trace(std::string name)
        : name_(std::move(name))
    {
        ++construction_count;
    }


    // --------------------------------------------------------
    // Copy constructor
    // --------------------------------------------------------

    Trace(const Trace& other)
        : name_(other.name_)
    {
        ++copy_count;
    }


    // --------------------------------------------------------
    // Move constructor
    // --------------------------------------------------------

    Trace(Trace&& other) noexcept
        : name_(std::move(other.name_))
    {
        ++move_count;
    }


    // --------------------------------------------------------
    // Destructor
    // --------------------------------------------------------

    ~Trace()
    {
        ++destruction_count;
    }


    // --------------------------------------------------------
    // Counter management
    // --------------------------------------------------------

    static void reset_counts()
    {
        construction_count = 0;

        copy_count = 0;

        move_count = 0;

        destruction_count = 0;
    }


    static void print_counts()
    {
        std::cout
            << "Ordinary constructions: "
            << construction_count << '\n';

        std::cout
            << "Copy constructions: "
            << copy_count << '\n';

        std::cout
            << "Move constructions: "
            << move_count << '\n';

        std::cout
            << "Destructions so far: "
            << destruction_count << '\n';
    }


    void display() const
    {
        std::cout
            << "Object: "
            << name_ << '\n';
    }
};


// ============================================================
// 2. FUNCTION RETURNING A PRVALUE
// ============================================================

Trace make_prvalue()
{
    return Trace{"prvalue-result"};
}


// ============================================================
// 3. FUNCTION RETURNING A NAMED LOCAL
// ============================================================

Trace make_named()
{
    Trace local{"named-local"};

    return local;
}


// ============================================================
// MAIN
// ============================================================

int main()
{
    // --------------------------------------------------------
    // TEST 1: DIRECT CONSTRUCTION
    // --------------------------------------------------------

    std::cout << "=== DIRECT CONSTRUCTION ===\n";

    Trace::reset_counts();

    {
        Trace object{"direct"};

        object.display();

        Trace::print_counts();
    }

    std::cout << "After scope:\n";

    Trace::print_counts();


    // --------------------------------------------------------
    // TEST 2: GUARANTEED COPY ELISION
    // --------------------------------------------------------

    std::cout << "\n=== GUARANTEED COPY ELISION ===\n";

    Trace::reset_counts();

    {
        Trace result = make_prvalue();

        result.display();

        Trace::print_counts();
    }

    std::cout << "After scope:\n";

    Trace::print_counts();


    // --------------------------------------------------------
    // TEST 3: NAMED RETURN VALUE OPTIMIZATION
    // --------------------------------------------------------

    std::cout << "\n=== NAMED RETURN VALUE OPTIMIZATION ===\n";

    Trace::reset_counts();

    {
        Trace result = make_named();

        result.display();

        Trace::print_counts();
    }

    std::cout << "After scope:\n";

    Trace::print_counts();


    // --------------------------------------------------------
    // TEST 4: SUMMARY
    // --------------------------------------------------------

    std::cout << "\n=== COPY ELISION SUMMARY ===\n";

    std::cout
        << "Prvalue return requires no separate move or copy.\n";

    std::cout
        << "NRVO is permitted but not guaranteed.\n";

    std::cout
        << "C++17 guarantees applicable same-type prvalue elision.\n";


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}