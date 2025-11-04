#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <cstdint>
#include <string>

// Instruction types for our simplified RISC architecture
enum class InstructionType {
    // Arithmetic
    ADD, SUB, MUL, DIV,
    // Logical
    AND, OR, XOR, NOT,
    // Memory
    LOAD, STORE,
    // Branch/Control
    BEQ, BNE, BLT, BGE, JUMP, JAL, JR,
    // Immediate operations
    ADDI, ANDI, ORI,
    // Special
    NOP, HALT
};

// Instruction format
enum class InstructionFormat {
    R_TYPE,  // Register type (add r1, r2, r3)
    I_TYPE,  // Immediate type (addi r1, r2, 100)
    J_TYPE,  // Jump type (jump 1000)
    HALT_TYPE
};

// Structure representing a decoded instruction
struct Instruction {
    InstructionType type;
    InstructionFormat format;

    // Register operands
    int rd;  // Destination register
    int rs1; // Source register 1
    int rs2; // Source register 2

    // Immediate value for I-type instructions
    int32_t immediate;

    // Target address for jumps
    uint32_t target;

    // Original encoded instruction
    uint32_t encoded;

    // Program counter
    uint32_t pc;

    Instruction() : type(InstructionType::NOP), format(InstructionFormat::R_TYPE),
                   rd(0), rs1(0), rs2(0), immediate(0), target(0),
                   encoded(0), pc(0) {}
};

// Instruction encoding/decoding utilities
class InstructionDecoder {
public:
    static Instruction decode(uint32_t encoded_instr, uint32_t pc);
    static uint32_t encode(const Instruction& instr);
    static std::string toString(const Instruction& instr);
    static InstructionFormat getFormat(InstructionType type);

private:
    static constexpr int OPCODE_BITS = 6;
    static constexpr int REGISTER_BITS = 5;
    static constexpr int IMMEDIATE_BITS = 16;
};

#endif // INSTRUCTION_H
