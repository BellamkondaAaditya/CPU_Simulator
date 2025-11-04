#ifndef CACHE_H
#define CACHE_H

#include <cstdint>
#include <vector>
#include <cmath>

// Cache line structure
struct CacheLine {
    bool valid;
    bool dirty;
    uint32_t tag;
    uint32_t lru_counter;
    std::vector<uint8_t> data;

    CacheLine(int block_size) : valid(false), dirty(false), tag(0),
                                 lru_counter(0), data(block_size, 0) {}
};

// Cache set (for set-associative cache)
struct CacheSet {
    std::vector<CacheLine> lines;

    CacheSet(int associativity, int block_size) {
        for (int i = 0; i < associativity; i++) {
            lines.emplace_back(block_size);
        }
    }
};

// Cache statistics
struct CacheStats {
    uint64_t accesses;
    uint64_t hits;
    uint64_t misses;
    uint64_t writebacks;
    uint64_t read_accesses;
    uint64_t write_accesses;

    CacheStats() : accesses(0), hits(0), misses(0), writebacks(0),
                   read_accesses(0), write_accesses(0) {}

    double getHitRate() const {
        return accesses > 0 ? static_cast<double>(hits) / accesses : 0.0;
    }

    double getMissRate() const {
        return accesses > 0 ? static_cast<double>(misses) / accesses : 0.0;
    }
};

// Replacement policies
enum class ReplacementPolicy {
    LRU,           // Least Recently Used
    FIFO,          // First In First Out
    RANDOM         // Random replacement
};

// Write policies
enum class WritePolicy {
    WRITE_THROUGH,  // Write to cache and lower level simultaneously
    WRITE_BACK      // Write to cache only, write to lower level on eviction
};

// Cache class
class Cache {
public:
    Cache(int size_kb, int block_size, int associativity,
          ReplacementPolicy replacement_policy = ReplacementPolicy::LRU,
          WritePolicy write_policy = WritePolicy::WRITE_BACK,
          Cache* next_level = nullptr);

    // Access methods
    bool read(uint32_t address, uint32_t& data, int& latency);
    bool write(uint32_t address, uint32_t data, int& latency);

    // Statistics
    const CacheStats& getStats() const { return stats; }
    void resetStats() { stats = CacheStats(); }

    // Configuration
    int getSize() const { return size_kb; }
    int getBlockSize() const { return block_size; }
    int getAssociativity() const { return associativity; }

private:
    // Configuration parameters
    int size_kb;
    int block_size;
    int associativity;
    int num_sets;
    int index_bits;
    int offset_bits;
    int tag_bits;

    ReplacementPolicy replacement_policy;
    WritePolicy write_policy;

    // Cache structure
    std::vector<CacheSet> sets;

    // Next level in hierarchy (L2 or main memory)
    Cache* next_level;

    // Statistics
    CacheStats stats;

    // Helper methods
    void parseAddress(uint32_t address, uint32_t& tag, uint32_t& index, uint32_t& offset);
    int findLine(uint32_t tag, CacheSet& set);
    int findVictim(CacheSet& set);
    void updateLRU(CacheSet& set, int line_index);
    bool accessNextLevel(uint32_t address, uint32_t& data, bool is_write, int& latency);
};

#endif // CACHE_H
