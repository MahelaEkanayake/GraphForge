#include <iostream>
#include <vector>
#include <utility>
#include <type_traits>
#include <cstddef>


// ============================================================
// 1. COPYABLE TYPE WITH POTENTIALLY THROWING MOVE CONSTRUCTOR
// ============================================================

class CopyPreferred
{
public:

    int value;

    static inline int copy_count = 0;

    static inline int move_count = 0;


    explicit CopyPreferred(int number)
        : value(number)
    {
        std::cout
            << "CopyPreferred constructed: "
            << value << '\n';
    }


    CopyPreferred(const CopyPreferred& other) noexcept
        : value(other.value)
    {
        ++copy_count;

        std::cout
            << "CopyPreferred copy constructor\n";
    }


    CopyPreferred(CopyPreferred&& other) noexcept(false)
        : value(other.value)
    {
        ++move_count;

        other.value = -1;

        std::cout
            << "CopyPreferred move constructor (potentially throwing)\n";
    }


    static void reset()
    {
        copy_count = 0;
        move_count = 0;
    }
};


// ============================================================
// 2. COPYABLE TYPE WITH NO-THROW MOVE CONSTRUCTOR
// ============================================================

class NoThrowMove
{
public:

    int value;

    static inline int copy_count = 0;

    static inline int move_count = 0;


    explicit NoThrowMove(int number)
        : value(number)
    {
        std::cout
            << "NoThrowMove constructed: "
            << value << '\n';
    }


    NoThrowMove(const NoThrowMove& other) noexcept
        : value(other.value)
    {
        ++copy_count;

        std::cout
            << "NoThrowMove copy constructor\n";
    }


    NoThrowMove(NoThrowMove&& other) noexcept
        : value(other.value)
    {
        ++move_count;

        other.value = -1;

        std::cout
            << "NoThrowMove move constructor (noexcept)\n";
    }


    static void reset()
    {
        copy_count = 0;
        move_count = 0;
    }
};


// ============================================================
// 3. MOVE-ONLY TYPE WITH POTENTIALLY THROWING MOVE
// ============================================================

class MoveOnlyThrowing
{
public:

    int value;


    explicit MoveOnlyThrowing(int number)
        : value(number)
    {
    }


    MoveOnlyThrowing(const MoveOnlyThrowing&) = delete;

    MoveOnlyThrowing& operator=(
        const MoveOnlyThrowing&) = delete;


    MoveOnlyThrowing(MoveOnlyThrowing&& other) noexcept(false)
        : value(other.value)
    {
        other.value = -1;
    }
};


// ============================================================
// 4. COMPILE-TIME TYPE VALIDATION
// ============================================================

static_assert(
    std::is_copy_constructible_v<CopyPreferred>
);

static_assert(
    std::is_move_constructible_v<CopyPreferred>
);

static_assert(
    !std::is_nothrow_move_constructible_v<CopyPreferred>
);


static_assert(
    std::is_copy_constructible_v<NoThrowMove>
);

static_assert(
    std::is_move_constructible_v<NoThrowMove>
);

static_assert(
    std::is_nothrow_move_constructible_v<NoThrowMove>
);


static_assert(
    !std::is_copy_constructible_v<MoveOnlyThrowing>
);

static_assert(
    std::is_move_constructible_v<MoveOnlyThrowing>
);

static_assert(
    !std::is_nothrow_move_constructible_v<MoveOnlyThrowing>
);


// ============================================================
// 5. VALIDATE MOVE_IF_NOEXCEPT RESULT TYPES
// ============================================================

using CopyPreferredResult =
    decltype(std::move_if_noexcept(
        std::declval<CopyPreferred&>()
    ));

using NoThrowMoveResult =
    decltype(std::move_if_noexcept(
        std::declval<NoThrowMove&>()
    ));

using MoveOnlyResult =
    decltype(std::move_if_noexcept(
        std::declval<MoveOnlyThrowing&>()
    ));


static_assert(
    std::is_same_v<
        CopyPreferredResult,
        const CopyPreferred&
    >
);


static_assert(
    std::is_same_v<
        NoThrowMoveResult,
        NoThrowMove&&
    >
);


static_assert(
    std::is_same_v<
        MoveOnlyResult,
        MoveOnlyThrowing&&
    >
);


// ============================================================
// MAIN
// ============================================================

int main()
{
    std::cout << std::boolalpha;


    // --------------------------------------------------------
    // TEST 1: TYPE TRAIT INSPECTION
    // --------------------------------------------------------

    std::cout << "=== NOEXCEPT TYPE TRAITS ===\n";

    std::cout
        << "CopyPreferred is copy constructible: "
        << std::is_copy_constructible_v<CopyPreferred>
        << '\n';

    std::cout
        << "CopyPreferred has noexcept move: "
        << std::is_nothrow_move_constructible_v<CopyPreferred>
        << '\n';


    std::cout
        << "NoThrowMove is copy constructible: "
        << std::is_copy_constructible_v<NoThrowMove>
        << '\n';

    std::cout
        << "NoThrowMove has noexcept move: "
        << std::is_nothrow_move_constructible_v<NoThrowMove>
        << '\n';


    std::cout
        << "MoveOnlyThrowing is copy constructible: "
        << std::is_copy_constructible_v<MoveOnlyThrowing>
        << '\n';

    std::cout
        << "MoveOnlyThrowing has noexcept move: "
        << std::is_nothrow_move_constructible_v<MoveOnlyThrowing>
        << '\n';


    // --------------------------------------------------------
    // TEST 2: MOVE_IF_NOEXCEPT RESULT
    // --------------------------------------------------------

    std::cout << "\n=== MOVE_IF_NOEXCEPT DECISION ===\n";

    std::cout
        << "CopyPreferred selects const reference: "
        << std::is_same_v<
               CopyPreferredResult,
               const CopyPreferred&
           >
        << '\n';

    std::cout
        << "NoThrowMove selects rvalue reference: "
        << std::is_same_v<
               NoThrowMoveResult,
               NoThrowMove&&
           >
        << '\n';

    std::cout
        << "MoveOnlyThrowing selects rvalue reference: "
        << std::is_same_v<
               MoveOnlyResult,
               MoveOnlyThrowing&&
           >
        << '\n';


    // --------------------------------------------------------
    // TEST 3: VECTOR REALLOCATION - COPYING PREFERRED
    // --------------------------------------------------------

    std::cout << "\n=== VECTOR REALLOCATION: COPY PREFERRED ===\n";

    CopyPreferred::reset();

    std::vector<CopyPreferred> copy_items;

    copy_items.emplace_back(10);

    const std::size_t old_copy_capacity =
        copy_items.capacity();

    std::cout
        << "Capacity before reserve: "
        << old_copy_capacity << '\n';


    // Force a new allocation.
    // The existing element must be transferred.

    copy_items.reserve(old_copy_capacity + 1);


    std::cout
        << "Capacity after reserve: "
        << copy_items.capacity() << '\n';

    std::cout
        << "Copy constructor calls: "
        << CopyPreferred::copy_count << '\n';

    std::cout
        << "Move constructor calls: "
        << CopyPreferred::move_count << '\n';


    // --------------------------------------------------------
    // TEST 4: VECTOR REALLOCATION - NO-THROW MOVE
    // --------------------------------------------------------

    std::cout << "\n=== VECTOR REALLOCATION: NO-THROW MOVE ===\n";

    NoThrowMove::reset();

    std::vector<NoThrowMove> move_items;

    move_items.emplace_back(20);

    const std::size_t old_move_capacity =
        move_items.capacity();

    std::cout
        << "Capacity before reserve: "
        << old_move_capacity << '\n';


    // Force a new allocation.

    move_items.reserve(old_move_capacity + 1);


    std::cout
        << "Capacity after reserve: "
        << move_items.capacity() << '\n';

    std::cout
        << "Copy constructor calls: "
        << NoThrowMove::copy_count << '\n';

    std::cout
        << "Move constructor calls: "
        << NoThrowMove::move_count << '\n';


    // --------------------------------------------------------
    // TEST 5: MOVE-ONLY POTENTIALLY THROWING TYPE
    // --------------------------------------------------------

    std::cout << "\n=== MOVE-ONLY POTENTIALLY THROWING TYPE ===\n";

    MoveOnlyThrowing move_only(30);

    auto&& selected =
        std::move_if_noexcept(move_only);

    std::cout
        << "Selected expression is rvalue reference: "
        << std::is_rvalue_reference_v<
               decltype(selected)
           >
        << '\n';

    std::cout
        << "Copy construction unavailable: "
        << !std::is_copy_constructible_v<MoveOnlyThrowing>
        << '\n';

    std::cout
        << "Move may throw: "
        << !std::is_nothrow_move_constructible_v<MoveOnlyThrowing>
        << '\n';


    // --------------------------------------------------------
    // TEST 6: NOEXCEPT EXPRESSION
    // --------------------------------------------------------

    std::cout << "\n=== NOEXCEPT EXPRESSION ===\n";

    std::cout
        << "NoThrowMove construction is noexcept: "
        << noexcept(
               NoThrowMove(std::declval<NoThrowMove&&>())
           )
        << '\n';

    std::cout
        << "CopyPreferred construction is noexcept: "
        << noexcept(
               CopyPreferred(
                   std::declval<CopyPreferred&&>()
               )
           )
        << '\n';


    std::cout << "\n=== PROGRAM FINISHED ===\n";

    return 0;
}