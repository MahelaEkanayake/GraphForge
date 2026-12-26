#include <iostream>
#include <unordered_map>
#include <cstdint>
#include <cstddef>

// ============================================================
// Utility: Print Unordered Map
// ============================================================

void print_map(
    const std::unordered_map<std::uint64_t, std::uint32_t>& mapping,
    const char* label
)
{
    std::cout << "\n=== " << label << " ===\n";

    std::cout << "Size: " << mapping.size() << '\n';

    for (const auto& [external_id, internal_id] : mapping)
    {
        std::cout << "External ID: " << external_id
                  << " -> Internal ID: " << internal_id << '\n';
    }

    if (mapping.empty())
    {
        std::cout << "<empty>\n";
    }
}


// ============================================================
// Main
// ============================================================

int main()
{
    // --------------------------------------------------------
    // 1. Create Empty Unordered Map
    // --------------------------------------------------------

    std::cout << "=== Create Empty Unordered Map ===\n";

    std::unordered_map<std::uint64_t, std::uint32_t> external_to_internal;

    std::cout << "Initial size: "
              << external_to_internal.size() << '\n';


    // --------------------------------------------------------
    // 2. Insert Entries
    // --------------------------------------------------------

    std::cout << "\n=== Insert Entries ===\n";

    external_to_internal.insert({10001, 0});
    external_to_internal.insert({45002, 1});
    external_to_internal.insert({78009, 2});
    external_to_internal.insert({99011, 3});

    print_map(external_to_internal, "After insert");


    // --------------------------------------------------------
    // 3. Insert Using operator[]
    // --------------------------------------------------------

    std::cout << "\n=== operator[] ===\n";

    external_to_internal[120000] = 4;

    std::cout << "Inserted external ID 120000\n";


    // --------------------------------------------------------
    // 4. Duplicate Key
    // --------------------------------------------------------

    std::cout << "\n=== Duplicate Key ===\n";

    auto [iterator, inserted] =
        external_to_internal.insert({10001, 999});

    std::cout << "Insertion successful: "
              << std::boolalpha << inserted << '\n';

    std::cout << "Existing internal ID: "
              << iterator->second << '\n';


    // --------------------------------------------------------
    // 5. Update Existing Entry
    // --------------------------------------------------------

    std::cout << "\n=== insert_or_assign() ===\n";

    external_to_internal.insert_or_assign(10001, 100);

    std::cout << "Updated internal ID: "
              << external_to_internal.at(10001) << '\n';


    // --------------------------------------------------------
    // 6. Find Key
    // --------------------------------------------------------

    std::cout << "\n=== find() ===\n";

    auto found = external_to_internal.find(45002);

    if (found != external_to_internal.end())
    {
        std::cout << "Found external ID: "
                  << found->first << '\n';

        std::cout << "Internal ID: "
                  << found->second << '\n';
    }


    // --------------------------------------------------------
    // 7. Check Key Existence
    // --------------------------------------------------------

    std::cout << "\n=== contains() ===\n";

    std::cout << "10001 exists: "
              << external_to_internal.contains(10001) << '\n';

    std::cout << "99999 exists: "
              << external_to_internal.contains(99999) << '\n';


    // --------------------------------------------------------
    // 8. Bucket Information
    // --------------------------------------------------------

    std::cout << "\n=== Bucket Information ===\n";

    std::cout << "Bucket count: "
              << external_to_internal.bucket_count() << '\n';

    std::cout << "Load factor: "
              << external_to_internal.load_factor() << '\n';

    std::cout << "Maximum load factor: "
              << external_to_internal.max_load_factor() << '\n';

    std::cout << "Bucket for external ID 10001: "
              << external_to_internal.bucket(10001) << '\n';


    // --------------------------------------------------------
    // 9. Inspect Buckets
    // --------------------------------------------------------

    std::cout << "\n=== Bucket Distribution ===\n";

    for (std::size_t i = 0;
         i < external_to_internal.bucket_count();
         ++i)
    {
        const auto count = external_to_internal.bucket_size(i);

        if (count > 0)
        {
            std::cout << "Bucket " << i
                      << " contains " << count
                      << " element(s)\n";
        }
    }


    // --------------------------------------------------------
    // 10. Reserve Buckets
    // --------------------------------------------------------

    std::cout << "\n=== reserve() ===\n";

    external_to_internal.reserve(1000);

    std::cout << "Bucket count after reserve: "
              << external_to_internal.bucket_count() << '\n';


    // --------------------------------------------------------
    // 11. Change Maximum Load Factor
    // --------------------------------------------------------

    std::cout << "\n=== max_load_factor() ===\n";

    external_to_internal.max_load_factor(0.7f);

    std::cout << "New maximum load factor: "
              << external_to_internal.max_load_factor() << '\n';


    // --------------------------------------------------------
    // 12. Insert More Entries
    // --------------------------------------------------------

    std::cout << "\n=== Insert More Entries ===\n";

    for (std::uint64_t i = 0; i < 10; ++i)
    {
        external_to_internal[200000 + i] =
            static_cast<std::uint32_t>(10 + i);
    }

    std::cout << "Final size: "
              << external_to_internal.size() << '\n';

    std::cout << "Final load factor: "
              << external_to_internal.load_factor() << '\n';


    // --------------------------------------------------------
    // 13. Erase Entry
    // --------------------------------------------------------

    std::cout << "\n=== erase() ===\n";

    external_to_internal.erase(45002);

    std::cout << "45002 exists: "
              << external_to_internal.contains(45002) << '\n';


    // --------------------------------------------------------
    // 14. Clear Map
    // --------------------------------------------------------

    std::cout << "\n=== clear() ===\n";

    external_to_internal.clear();

    std::cout << "Final size: "
              << external_to_internal.size() << '\n';


    // --------------------------------------------------------
    // 15. Program Finished
    // --------------------------------------------------------

    std::cout << "\n=== Program Finished ===\n";

    return 0;
}