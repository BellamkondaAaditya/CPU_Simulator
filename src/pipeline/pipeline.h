#ifndef PIPELINE_H
#define PIPELINE_H

#include "../instruction.h"
#include <cstdint>
#include <array>

// Pipeline register structures for data passing between stages
struct IF_ID_Register {
    Instruction instruction;
    uint32_t pc;
    bool valid;

    IF_ID_Register() : pc(0), valid(false) {}
};

struct ID_EX_Register {
    Instruction instruction;
    uint32_t pc;
    int32_t rs1_value;
    int32_t rs2_value;
    bool valid;

    ID_EX_Register() : pc(0), rs1_value(0), rs2_value(0), valid(false) {}
};

struct EX_MEM_Register {
    Instruction instruction;
    uint32_t pc;
    int32_t alu_result;
    int32_t rs2_value; // For stores
    uint32_t branch_target;
    bool branch_taken;
    bool valid;

    EX_MEM_Register() : pc(0), alu_result(0), rs2_value(0),
                        branch_target(0), branch_taken(false), valid(false) {}
};

struct MEM_WB_Register {
    Instruction instruction;
    uint32_t pc;
    int32_t result;
    int32_t memory_data;
    bool valid;

    MEM_WB_Register() : pc(0), result(0), memory_data(0), valid(false) {}
};

// Hazard detection and forwarding unit
enum class ForwardingSource {
    NONE,
    EX_MEM,
    MEM_WB
};

struct HazardUnit {
    bool stall_IF;
    bool stall_ID;
    bool flush_IF;
    bool flush_ID;
    bool flush_EX;

    ForwardingSource forward_rs1;
    ForwardingSource forward_rs2;

    HazardUnit() : stall_IF(false), stall_ID(false),
                   flush_IF(false), flush_ID(false), flush_EX(false),
                   forward_rs1(ForwardingSource::NONE),
                   forward_rs2(ForwardingSource::NONE) {}
};

// Pipeline statistics
struct PipelineStats {
    uint64_t cycles;
    uint64_t instructions_issued;
    uint64_t instructions_completed;

    uint64_t data_hazards;
    uint64_t control_hazards;
    uint64_t structural_hazards;

    uint64_t stalls;
    uint64_t flushes;

    PipelineStats() : cycles(0), instructions_issued(0), instructions_completed(0),
                      data_hazards(0), control_hazards(0), structural_hazards(0),
                      stalls(0), flushes(0) {}

    double getCPI() const {
        return instructions_completed > 0 ?
               static_cast<double>(cycles) / instructions_completed : 0.0;
    }

    double getIPC() const {
        return cycles > 0 ?
               static_cast<double>(instructions_completed) / cycles : 0.0;
    }
};

#endif // PIPELINE_H
