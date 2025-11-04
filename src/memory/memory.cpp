#include "memory.h"
#include <cstring>
#include <stdexcept>

Memory::Memory(uint32_t size_bytes)
    : size_bytes(size_bytes), read_count(0), write_count(0) {
    data.resize(size_bytes, 0);
}

uint32_t Memory::read(uint32_t address) {
    if (address + 3 >= size_bytes) {
        throw std::out_of_range("Memory read out of bounds");
    }

    read_count++;

    uint32_t value = 0;
    value |= static_cast<uint32_t>(data[address]) << 24;
    value |= static_cast<uint32_t>(data[address + 1]) << 16;
    value |= static_cast<uint32_t>(data[address + 2]) << 8;
    value |= static_cast<uint32_t>(data[address + 3]);

    return value;
}

void Memory::write(uint32_t address, uint32_t value) {
    if (address + 3 >= size_bytes) {
        throw std::out_of_range("Memory write out of bounds");
    }

    write_count++;

    data[address] = (value >> 24) & 0xFF;
    data[address + 1] = (value >> 16) & 0xFF;
    data[address + 2] = (value >> 8) & 0xFF;
    data[address + 3] = value & 0xFF;
}

void Memory::loadProgram(const std::vector<uint32_t>& instructions, uint32_t start_address) {
    for (size_t i = 0; i < instructions.size(); i++) {
        write(start_address + i * 4, instructions[i]);
    }
}

void Memory::loadData(const std::vector<uint32_t>& data_values, uint32_t start_address) {
    for (size_t i = 0; i < data_values.size(); i++) {
        write(start_address + i * 4, data_values[i]);
    }
}
