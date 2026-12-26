#include <iostream>
#include <unordered_map>
#include <cstdint>

struct ModuloHash
{
    std::size_t operator()(std::uint32_t value) const noexcept
    {
        return value % 5;
    }
};

int main()
{
    std::unordered_map<
        std::uint32_t,
        std::uint32_t,
        ModuloHash
    > vertices;

    vertices.emplace(10, 100);
    vertices.emplace(15, 200);
    vertices.emplace(20, 300);
    vertices.emplace(25, 400);

    std::cout << "=== Hash Collision Demonstration ===\n";

    for (const auto& [key, value] : vertices)
    {
        std::cout << "Key: " << key
                  << ", Value: " << value
                  << ", Hash: " << ModuloHash{}(key)
                  << ", Bucket: " << vertices.bucket(key)
                  << '\n';
    }

    std::cout << "\nBucket count: "
              << vertices.bucket_count() << '\n';

    std::cout << "Bucket size for key 10: "
              << vertices.bucket_size(vertices.bucket(10)) << '\n';

    return 0;
}