#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <vector>

// Main memory class
class Memory {
public:
    Memory(uint32_t size_bytes);

    // Read/Write operations
    uint32_t read(uint32_t address);
    void write(uint32_t address, uint32_t data);

    // Bulk operations for loading programs
    void loadProgram(const std::vector<uint32_t>& instructions, uint32_t start_address = 0);
    void loadData(const std::vector<uint32_t>& data, uint32_t start_address);

    // Statistics
    uint64_t getReadCount() const { return read_count; }
    uint64_t getWriteCount() const { return write_count; }
    void resetStats() { read_count = 0; write_count = 0; }

    uint32_t getSize() const { return size_bytes; }

private:
    std::vector<uint8_t> data;
    uint32_t size_bytes;

    uint64_t read_count;
    uint64_t write_count;
};

#endif // MEMORY_H
