#include "instruction.h"
#include <sstream>
#include <iomanip>

Instruction InstructionDecoder::decode(uint32_t encoded, uint32_t pc) {
    Instruction instr;
    instr.encoded = encoded;
    instr.pc = pc;

    // Extract opcode (bits 26-31)
    uint32_t opcode = (encoded >> 26) & 0x3F;

    // Decode based on opcode
    switch (opcode) {
        case 0x00: // ADD
            instr.type = InstructionType::ADD;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x01: // SUB
            instr.type = InstructionType::SUB;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x02: // MUL
            instr.type = InstructionType::MUL;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x03: // DIV
            instr.type = InstructionType::DIV;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x04: // AND
            instr.type = InstructionType::AND;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x05: // OR
            instr.type = InstructionType::OR;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x06: // XOR
            instr.type = InstructionType::XOR;
            instr.format = InstructionFormat::R_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.rs2 = (encoded >> 11) & 0x1F;
            break;

        case 0x08: // ADDI
            instr.type = InstructionType::ADDI;
            instr.format = InstructionFormat::I_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF); // Sign extend
            break;

        case 0x09: // ANDI
            instr.type = InstructionType::ANDI;
            instr.format = InstructionFormat::I_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.immediate = encoded & 0xFFFF;
            break;

        case 0x0A: // ORI
            instr.type = InstructionType::ORI;
            instr.format = InstructionFormat::I_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F;
            instr.immediate = encoded & 0xFFFF;
            break;

        case 0x10: // LOAD
            instr.type = InstructionType::LOAD;
            instr.format = InstructionFormat::I_TYPE;
            instr.rd = (encoded >> 21) & 0x1F;
            instr.rs1 = (encoded >> 16) & 0x1F; // Base register
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF); // Offset
            break;

        case 0x11: // STORE
            instr.type = InstructionType::STORE;
            instr.format = InstructionFormat::I_TYPE;
            instr.rs2 = (encoded >> 21) & 0x1F; // Data register
            instr.rs1 = (encoded >> 16) & 0x1F; // Base register
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF); // Offset
            break;

        case 0x18: // BEQ
            instr.type = InstructionType::BEQ;
            instr.format = InstructionFormat::I_TYPE;
            instr.rs1 = (encoded >> 21) & 0x1F;
            instr.rs2 = (encoded >> 16) & 0x1F;
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF);
            break;

        case 0x19: // BNE
            instr.type = InstructionType::BNE;
            instr.format = InstructionFormat::I_TYPE;
            instr.rs1 = (encoded >> 21) & 0x1F;
            instr.rs2 = (encoded >> 16) & 0x1F;
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF);
            break;

        case 0x1A: // BLT
            instr.type = InstructionType::BLT;
            instr.format = InstructionFormat::I_TYPE;
            instr.rs1 = (encoded >> 21) & 0x1F;
            instr.rs2 = (encoded >> 16) & 0x1F;
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF);
            break;

        case 0x1B: // BGE
            instr.type = InstructionType::BGE;
            instr.format = InstructionFormat::I_TYPE;
            instr.rs1 = (encoded >> 21) & 0x1F;
            instr.rs2 = (encoded >> 16) & 0x1F;
            instr.immediate = static_cast<int16_t>(encoded & 0xFFFF);
            break;

        case 0x20: // JUMP
            instr.type = InstructionType::JUMP;
            instr.format = InstructionFormat::J_TYPE;
            instr.target = encoded & 0x3FFFFFF;
            break;

        case 0x21: // JAL (Jump and Link)
            instr.type = InstructionType::JAL;
            instr.format = InstructionFormat::J_TYPE;
            instr.rd = 31; // Link register
            instr.target = encoded & 0x3FFFFFF;
            break;

        case 0x22: // JR (Jump Register)
            instr.type = InstructionType::JR;
            instr.format = InstructionFormat::R_TYPE;
            instr.rs1 = (encoded >> 21) & 0x1F;
            break;

        case 0x3F: // HALT
            instr.type = InstructionType::HALT;
            instr.format = InstructionFormat::HALT_TYPE;
            break;

        default: // NOP
            instr.type = InstructionType::NOP;
            instr.format = InstructionFormat::R_TYPE;
            break;
    }

    return instr;
}

uint32_t InstructionDecoder::encode(const Instruction& instr) {
    uint32_t encoded = 0;
    uint32_t opcode = 0;

    // Map instruction type to opcode
    switch (instr.type) {
        case InstructionType::ADD: opcode = 0x00; break;
        case InstructionType::SUB: opcode = 0x01; break;
        case InstructionType::MUL: opcode = 0x02; break;
        case InstructionType::DIV: opcode = 0x03; break;
        case InstructionType::AND: opcode = 0x04; break;
        case InstructionType::OR:  opcode = 0x05; break;
        case InstructionType::XOR: opcode = 0x06; break;
        case InstructionType::ADDI: opcode = 0x08; break;
        case InstructionType::ANDI: opcode = 0x09; break;
        case InstructionType::ORI:  opcode = 0x0A; break;
        case InstructionType::LOAD: opcode = 0x10; break;
        case InstructionType::STORE: opcode = 0x11; break;
        case InstructionType::BEQ: opcode = 0x18; break;
        case InstructionType::BNE: opcode = 0x19; break;
        case InstructionType::BLT: opcode = 0x1A; break;
        case InstructionType::BGE: opcode = 0x1B; break;
        case InstructionType::JUMP: opcode = 0x20; break;
        case InstructionType::JAL: opcode = 0x21; break;
        case InstructionType::JR: opcode = 0x22; break;
        case InstructionType::HALT: opcode = 0x3F; break;
        default: opcode = 0x00; break; // NOP
    }

    encoded |= (opcode << 26);

    switch (instr.format) {
        case InstructionFormat::R_TYPE:
            encoded |= ((instr.rd & 0x1F) << 21);
            encoded |= ((instr.rs1 & 0x1F) << 16);
            encoded |= ((instr.rs2 & 0x1F) << 11);
            break;

        case InstructionFormat::I_TYPE:
            if (instr.type == InstructionType::STORE) {
                encoded |= ((instr.rs2 & 0x1F) << 21);
                encoded |= ((instr.rs1 & 0x1F) << 16);
            } else {
                encoded |= ((instr.rd & 0x1F) << 21);
                encoded |= ((instr.rs1 & 0x1F) << 16);
            }
            encoded |= (instr.immediate & 0xFFFF);
            break;

        case InstructionFormat::J_TYPE:
            encoded |= (instr.target & 0x3FFFFFF);
            break;

        case InstructionFormat::HALT_TYPE:
            // No additional encoding needed
            break;
    }

    return encoded;
}

std::string InstructionDecoder::toString(const Instruction& instr) {
    std::stringstream ss;

    switch (instr.type) {
        case InstructionType::ADD:
            ss << "ADD R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::SUB:
            ss << "SUB R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::MUL:
            ss << "MUL R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::DIV:
            ss << "DIV R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::AND:
            ss << "AND R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::OR:
            ss << "OR R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::XOR:
            ss << "XOR R" << instr.rd << ", R" << instr.rs1 << ", R" << instr.rs2;
            break;
        case InstructionType::ADDI:
            ss << "ADDI R" << instr.rd << ", R" << instr.rs1 << ", " << instr.immediate;
            break;
        case InstructionType::ANDI:
            ss << "ANDI R" << instr.rd << ", R" << instr.rs1 << ", " << instr.immediate;
            break;
        case InstructionType::ORI:
            ss << "ORI R" << instr.rd << ", R" << instr.rs1 << ", " << instr.immediate;
            break;
        case InstructionType::LOAD:
            ss << "LOAD R" << instr.rd << ", " << instr.immediate << "(R" << instr.rs1 << ")";
            break;
        case InstructionType::STORE:
            ss << "STORE R" << instr.rs2 << ", " << instr.immediate << "(R" << instr.rs1 << ")";
            break;
        case InstructionType::BEQ:
            ss << "BEQ R" << instr.rs1 << ", R" << instr.rs2 << ", " << instr.immediate;
            break;
        case InstructionType::BNE:
            ss << "BNE R" << instr.rs1 << ", R" << instr.rs2 << ", " << instr.immediate;
            break;
        case InstructionType::BLT:
            ss << "BLT R" << instr.rs1 << ", R" << instr.rs2 << ", " << instr.immediate;
            break;
        case InstructionType::BGE:
            ss << "BGE R" << instr.rs1 << ", R" << instr.rs2 << ", " << instr.immediate;
            break;
        case InstructionType::JUMP:
            ss << "JUMP " << instr.target;
            break;
        case InstructionType::JAL:
            ss << "JAL " << instr.target;
            break;
        case InstructionType::JR:
            ss << "JR R" << instr.rs1;
            break;
        case InstructionType::HALT:
            ss << "HALT";
            break;
        case InstructionType::NOP:
            ss << "NOP";
            break;
        default:
            ss << "UNKNOWN";
            break;
    }

    return ss.str();
}

InstructionFormat InstructionDecoder::getFormat(InstructionType type) {
    switch (type) {
        case InstructionType::ADD:
        case InstructionType::SUB:
        case InstructionType::MUL:
        case InstructionType::DIV:
        case InstructionType::AND:
        case InstructionType::OR:
        case InstructionType::XOR:
        case InstructionType::JR:
            return InstructionFormat::R_TYPE;

        case InstructionType::ADDI:
        case InstructionType::ANDI:
        case InstructionType::ORI:
        case InstructionType::LOAD:
        case InstructionType::STORE:
        case InstructionType::BEQ:
        case InstructionType::BNE:
        case InstructionType::BLT:
        case InstructionType::BGE:
            return InstructionFormat::I_TYPE;

        case InstructionType::JUMP:
        case InstructionType::JAL:
            return InstructionFormat::J_TYPE;

        case InstructionType::HALT:
            return InstructionFormat::HALT_TYPE;

        default:
            return InstructionFormat::R_TYPE;
    }
}
