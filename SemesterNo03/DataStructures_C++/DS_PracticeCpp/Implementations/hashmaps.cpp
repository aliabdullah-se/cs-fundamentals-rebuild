#include <array>
#include <cstddef>
#include <functional>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class HashTable
{
    using Entry = std::pair<std::string, int>;
    static constexpr std::size_t bucketCount = 8;
    std::array<std::vector<Entry>, bucketCount> buckets;

    static std::size_t bucketFor(const std::string &key)
    {
        return std::hash<std::string>{}(key) % bucketCount;
    }

public:
    void insertOrAssign(const std::string &key, int value)
    {
        auto &bucket = buckets[bucketFor(key)];
        // Different keys can share a bucket. Compare the complete key before deciding whether
        // to update a value or append another entry.
        for (auto &entry : bucket)
        {
            if (entry.first == key)
            {
                // Replace the matching value in place so the bucket retains one entry for this key.
                entry.second = value;
                return;
            }
        }
        // Colliding keys share a bucket and are distinguished by their full strings.
        bucket.emplace_back(key, value);
    }

    std::optional<int> find(const std::string &key) const
    {
        for (const auto &entry : buckets[bucketFor(key)])
        {
            if (entry.first == key)
                return entry.second;
        }
        return std::nullopt;
    }
};

int main()
{
    HashTable scores;
    scores.insertOrAssign("Ada", 90);
    scores.insertOrAssign("Alan", 87);
    scores.insertOrAssign("Ada", 96);

    if (const auto score = scores.find("Ada"))
        std::cout << "Ada: " << *score << '\n';
    if (!scores.find("Grace"))
        std::cout << "Grace was not found.\n";
    return 0;
}
