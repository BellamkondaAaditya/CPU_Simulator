#include "cache.h"
#include <cmath>
#include <cstdlib>
#include <algorithm>

Cache::Cache(int size_kb, int block_size, int associativity,
             ReplacementPolicy replacement_policy, WritePolicy write_policy,
             Cache* next_level)
    : size_kb(size_kb), block_size(block_size), associativity(associativity),
      replacement_policy(replacement_policy), write_policy(write_policy),
      next_level(next_level) {

    // Calculate cache parameters
    int total_size = size_kb * 1024;
    int num_blocks = total_size / block_size;
    num_sets = num_blocks / associativity;

    offset_bits = static_cast<int>(log2(block_size));
    index_bits = static_cast<int>(log2(num_sets));
    tag_bits = 32 - offset_bits - index_bits;

    // Initialize cache sets
    for (int i = 0; i < num_sets; i++) {
        sets.emplace_back(associativity, block_size);
    }
}

void Cache::parseAddress(uint32_t address, uint32_t& tag, uint32_t& index, uint32_t& offset) {
    offset = address & ((1 << offset_bits) - 1);
    index = (address >> offset_bits) & ((1 << index_bits) - 1);
    tag = address >> (offset_bits + index_bits);
}

int Cache::findLine(uint32_t tag, CacheSet& set) {
    for (size_t i = 0; i < set.lines.size(); i++) {
        if (set.lines[i].valid && set.lines[i].tag == tag) {
            return i;
        }
    }
    return -1; // Not found
}

int Cache::findVictim(CacheSet& set) {
    // First check for invalid lines
    for (size_t i = 0; i < set.lines.size(); i++) {
        if (!set.lines[i].valid) {
            return i;
        }
    }

    // All lines valid, use replacement policy
    switch (replacement_policy) {
        case ReplacementPolicy::LRU: {
            // Find line with maximum LRU counter (least recently used)
            int victim = 0;
            uint32_t max_lru = set.lines[0].lru_counter;
            for (size_t i = 1; i < set.lines.size(); i++) {
                if (set.lines[i].lru_counter > max_lru) {
                    max_lru = set.lines[i].lru_counter;
                    victim = i;
                }
            }
            return victim;
        }

        case ReplacementPolicy::RANDOM:
            return rand() % set.lines.size();

        case ReplacementPolicy::FIFO:
            // For FIFO, we use LRU counter as arrival time
            return findVictim(set); // Same as LRU for simplicity

        default:
            return 0;
    }
}

void Cache::updateLRU(CacheSet& set, int accessed_line) {
    if (replacement_policy != ReplacementPolicy::LRU) {
        return;
    }

    // Increment all counters
    for (auto& line : set.lines) {
        if (line.valid) {
            line.lru_counter++;
        }
    }

    // Reset accessed line counter to 0 (most recently used)
    set.lines[accessed_line].lru_counter = 0;
}

bool Cache::accessNextLevel(uint32_t address, uint32_t& data, bool is_write, int& latency) {
    if (next_level != nullptr) {
        // Access next level cache
        if (is_write) {
            return next_level->write(address, data, latency);
        } else {
            return next_level->read(address, data, latency);
        }
    } else {
        // Access main memory (simulate with constant latency)
        latency += 100; // Main memory latency
        return true;
    }
}

bool Cache::read(uint32_t address, uint32_t& data, int& latency) {
    stats.accesses++;
    stats.read_accesses++;

    uint32_t tag, index, offset;
    parseAddress(address, tag, index, offset);

    CacheSet& set = sets[index];
    int line_index = findLine(tag, set);

    if (line_index >= 0) {
        // Cache hit
        stats.hits++;
        latency += 1; // L1 hit latency
        updateLRU(set, line_index);

        // Extract data from cache line
        uint32_t* data_ptr = reinterpret_cast<uint32_t*>(&set.lines[line_index].data[offset]);
        data = *data_ptr;

        return true;
    } else {
        // Cache miss
        stats.misses++;

        // Find victim line
        int victim = findVictim(set);
        CacheLine& victim_line = set.lines[victim];

        // Write back if dirty (write-back policy)
        if (victim_line.valid && victim_line.dirty && write_policy == WritePolicy::WRITE_BACK) {
            stats.writebacks++;
            uint32_t victim_address = (victim_line.tag << (offset_bits + index_bits)) | (index << offset_bits);
            uint32_t dummy_data = 0;
            accessNextLevel(victim_address, dummy_data, true, latency);
        }

        // Fetch from next level
        accessNextLevel(address, data, false, latency);

        // Update cache line
        victim_line.valid = true;
        victim_line.dirty = false;
        victim_line.tag = tag;

        // Store data in cache line
        uint32_t* data_ptr = reinterpret_cast<uint32_t*>(&victim_line.data[offset]);
        *data_ptr = data;

        updateLRU(set, victim);

        latency += 1; // Add cache access latency

        return true;
    }
}

bool Cache::write(uint32_t address, uint32_t data, int& latency) {
    stats.accesses++;
    stats.write_accesses++;

    uint32_t tag, index, offset;
    parseAddress(address, tag, index, offset);

    CacheSet& set = sets[index];
    int line_index = findLine(tag, set);

    if (line_index >= 0) {
        // Cache hit
        stats.hits++;
        latency += 1; // Cache write latency

        CacheLine& line = set.lines[line_index];
        uint32_t* data_ptr = reinterpret_cast<uint32_t*>(&line.data[offset]);
        *data_ptr = data;

        if (write_policy == WritePolicy::WRITE_BACK) {
            line.dirty = true;
        } else {
            // Write through - also write to next level
            accessNextLevel(address, data, true, latency);
        }

        updateLRU(set, line_index);
        return true;

    } else {
        // Cache miss on write
        stats.misses++;

        // Allocate line (write-allocate policy)
        int victim = findVictim(set);
        CacheLine& victim_line = set.lines[victim];

        // Write back if dirty
        if (victim_line.valid && victim_line.dirty && write_policy == WritePolicy::WRITE_BACK) {
            stats.writebacks++;
            uint32_t victim_address = (victim_line.tag << (offset_bits + index_bits)) | (index << offset_bits);
            uint32_t dummy_data = 0;
            accessNextLevel(victim_address, dummy_data, true, latency);
        }

        // Fetch block from next level
        uint32_t fetched_data;
        accessNextLevel(address, fetched_data, false, latency);

        // Update cache line
        victim_line.valid = true;
        victim_line.tag = tag;

        // Write data
        uint32_t* data_ptr = reinterpret_cast<uint32_t*>(&victim_line.data[offset]);
        *data_ptr = data;

        if (write_policy == WritePolicy::WRITE_BACK) {
            victim_line.dirty = true;
        } else {
            victim_line.dirty = false;
            accessNextLevel(address, data, true, latency);
        }

        updateLRU(set, victim);
        latency += 1; // Cache access latency

        return true;
    }
}
