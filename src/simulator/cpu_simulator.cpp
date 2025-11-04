#include "cpu_simulator.h"
#include <iostream>
#include <iomanip>

CPUSimulator::CPUSimulator(const CPUConfig& config)
    : config(config), pc(0), halted(false), branch_taken_ex(false), branch_target_ex(0) {

    // Initialize registers to 0
    registers.fill(0);

    // Initialize memory
    memory = std::make_unique<Memory>(config.memory_size);

    // Initialize cache hierarchy (L1 -> L2 -> Memory)
    l2_cache = std::make_unique<Cache>(
        config.l2_cache_size,
        config.l2_block_size,
        config.l2_associativity,
        ReplacementPolicy::LRU,
        WritePolicy::WRITE_BACK,
        nullptr // L2 connects to main memory
    );

    l1_cache = std::make_unique<Cache>(
        config.l1_cache_size,
        config.l1_block_size,
        config.l1_associativity,
        ReplacementPolicy::LRU,
        WritePolicy::WRITE_BACK,
        l2_cache.get() // L1 connects to L2
    );

    // Initialize branch predictor
    branch_predictor.reset(createPredictor(config.predictor_type, config.predictor_table_size));
}

CPUSimulator::~CPUSimulator() = default;

void CPUSimulator::loadProgram(const std::vector<uint32_t>& instructions) {
    memory->loadProgram(instructions, 0);
}

void CPUSimulator::reset() {
    pc = 0;
    halted = false;
    registers.fill(0);

    if_id = IF_ID_Register();
    id_ex = ID_EX_Register();
    ex_mem = EX_MEM_Register();
    mem_wb = MEM_WB_Register();

    pipeline_stats = PipelineStats();
    l1_cache->resetStats();
    l2_cache->resetStats();
    branch_predictor->resetStats();
}

void CPUSimulator::run(int max_cycles) {
    int cycles = 0;
    while (!halted && (max_cycles < 0 || cycles < max_cycles)) {
        step();
        cycles++;

        // Safety check to prevent infinite loops
        if (cycles > 100000) {
            std::cerr << "Warning: Simulation exceeded 100000 cycles. Terminating.\n";
            break;
        }
    }
}

void CPUSimulator::step() {
    if (halted) return;

    pipeline_stats.cycles++;

    // Detect hazards
    HazardUnit hazards = detectHazards();

    // Execute pipeline stages in reverse order (WB -> IF)
    writeback();
    memory_access();
    execute();
    decode();
    fetch();

    // Handle hazards
    handleHazards(hazards);
}

void CPUSimulator::fetch() {
    // Check if fetch should stall
    if (halted) return;

    // Fetch instruction from memory
    int latency = 0;
    uint32_t encoded_instr = 0;

    // Try to read from cache
    if (l1_cache->read(pc, encoded_instr, latency)) {
        // Decode instruction
        Instruction instr = InstructionDecoder::decode(encoded_instr, pc);

        if (instr.type == InstructionType::HALT) {
            halted = true;
            return;
        }

        // Update IF/ID register
        if_id.instruction = instr;
        if_id.pc = pc;
        if_id.valid = true;

        // Update PC (default sequential)
        pc += 4;

        pipeline_stats.instructions_issued++;
    } else {
        // Instruction cache miss (should not happen with our simple model)
        encoded_instr = memory->read(pc);
        Instruction instr = InstructionDecoder::decode(encoded_instr, pc);

        if (instr.type == InstructionType::HALT) {
            halted = true;
            return;
        }

        if_id.instruction = instr;
        if_id.pc = pc;
        if_id.valid = true;

        pc += 4;
        pipeline_stats.instructions_issued++;
    }
}

void CPUSimulator::decode() {
    if (!if_id.valid) {
        id_ex.valid = false;
        return;
    }

    Instruction& instr = if_id.instruction;

    // Read register values
    int32_t rs1_val = (instr.rs1 != 0) ? registers[instr.rs1] : 0;
    int32_t rs2_val = (instr.rs2 != 0) ? registers[instr.rs2] : 0;

    // Update ID/EX register
    id_ex.instruction = instr;
    id_ex.pc = if_id.pc;
    id_ex.rs1_value = rs1_val;
    id_ex.rs2_value = rs2_val;
    id_ex.valid = true;
}

void CPUSimulator::execute() {
    if (!id_ex.valid) {
        ex_mem.valid = false;
        return;
    }

    Instruction& instr = id_ex.instruction;
    int32_t result = 0;
    bool branch_taken = false;
    uint32_t branch_target = 0;

    int32_t op1 = id_ex.rs1_value;
    int32_t op2 = id_ex.rs2_value;

    // Execute based on instruction type
    switch (instr.type) {
        case InstructionType::ADD:
            result = op1 + op2;
            break;

        case InstructionType::SUB:
            result = op1 - op2;
            break;

        case InstructionType::MUL:
            result = op1 * op2;
            break;

        case InstructionType::DIV:
            result = (op2 != 0) ? op1 / op2 : 0;
            break;

        case InstructionType::AND:
            result = op1 & op2;
            break;

        case InstructionType::OR:
            result = op1 | op2;
            break;

        case InstructionType::XOR:
            result = op1 ^ op2;
            break;

        case InstructionType::ADDI:
            result = op1 + instr.immediate;
            break;

        case InstructionType::ANDI:
            result = op1 & instr.immediate;
            break;

        case InstructionType::ORI:
            result = op1 | instr.immediate;
            break;

        case InstructionType::LOAD:
            result = op1 + instr.immediate; // Calculate address
            break;

        case InstructionType::STORE:
            result = op1 + instr.immediate; // Calculate address
            break;

        case InstructionType::BEQ:
            branch_taken = (op1 == op2);
            branch_target = id_ex.pc + (instr.immediate << 2);
            break;

        case InstructionType::BNE:
            branch_taken = (op1 != op2);
            branch_target = id_ex.pc + (instr.immediate << 2);
            break;

        case InstructionType::BLT:
            branch_taken = (op1 < op2);
            branch_target = id_ex.pc + (instr.immediate << 2);
            break;

        case InstructionType::BGE:
            branch_taken = (op1 >= op2);
            branch_target = id_ex.pc + (instr.immediate << 2);
            break;

        case InstructionType::JUMP:
            branch_taken = true;
            branch_target = instr.target << 2;
            break;

        case InstructionType::JAL:
            result = id_ex.pc + 4; // Save return address
            branch_taken = true;
            branch_target = instr.target << 2;
            break;

        case InstructionType::JR:
            branch_taken = true;
            branch_target = op1;
            break;

        default:
            result = 0;
            break;
    }

    // Handle branch prediction
    if (isBranch(instr)) {
        bool predicted = config.enable_branch_prediction ?
                        branch_predictor->predict(id_ex.pc) : false;

        if (predicted != branch_taken) {
            // Misprediction - need to flush and correct PC
            pipeline_stats.control_hazards++;
            branch_taken_ex = branch_taken;
            branch_target_ex = branch_taken ? branch_target : id_ex.pc + 4;
        }

        // Update predictor
        if (config.enable_branch_prediction) {
            branch_predictor->update(id_ex.pc, branch_taken);
        }
    }

    // Update EX/MEM register
    ex_mem.instruction = instr;
    ex_mem.pc = id_ex.pc;
    ex_mem.alu_result = result;
    ex_mem.rs2_value = op2;
    ex_mem.branch_taken = branch_taken;
    ex_mem.branch_target = branch_target;
    ex_mem.valid = true;
}

void CPUSimulator::memory_access() {
    if (!ex_mem.valid) {
        mem_wb.valid = false;
        return;
    }

    Instruction& instr = ex_mem.instruction;
    int32_t memory_data = 0;

    if (instr.type == InstructionType::LOAD) {
        uint32_t addr = ex_mem.alu_result;
        int latency = 0;
        uint32_t data;

        if (l1_cache->read(addr, data, latency)) {
            memory_data = static_cast<int32_t>(data);
        } else {
            memory_data = static_cast<int32_t>(memory->read(addr));
        }

    } else if (instr.type == InstructionType::STORE) {
        uint32_t addr = ex_mem.alu_result;
        uint32_t data = static_cast<uint32_t>(ex_mem.rs2_value);
        int latency = 0;

        l1_cache->write(addr, data, latency);
    }

    // Update MEM/WB register
    mem_wb.instruction = instr;
    mem_wb.pc = ex_mem.pc;
    mem_wb.result = ex_mem.alu_result;
    mem_wb.memory_data = memory_data;
    mem_wb.valid = true;
}

void CPUSimulator::writeback() {
    if (!mem_wb.valid) return;

    Instruction& instr = mem_wb.instruction;

    // Write result to register file
    if (instr.rd != 0) { // Register 0 is hardwired to 0
        if (instr.type == InstructionType::LOAD) {
            registers[instr.rd] = mem_wb.memory_data;
        } else if (instr.type != InstructionType::STORE &&
                   instr.type != InstructionType::BEQ &&
                   instr.type != InstructionType::BNE &&
                   instr.type != InstructionType::BLT &&
                   instr.type != InstructionType::BGE &&
                   instr.type != InstructionType::JUMP &&
                   instr.type != InstructionType::JR) {
            registers[instr.rd] = mem_wb.result;
        }
    }

    pipeline_stats.instructions_completed++;
}

HazardUnit CPUSimulator::detectHazards() {
    HazardUnit hazards;

    // Data hazard detection
    if (id_ex.valid && if_id.valid) {
        // Check for load-use hazard
        if (isLoad(id_ex.instruction)) {
            if (id_ex.instruction.rd == if_id.instruction.rs1 ||
                id_ex.instruction.rd == if_id.instruction.rs2) {
                hazards.stall_IF = true;
                hazards.stall_ID = true;
                hazards.flush_EX = true;
                pipeline_stats.data_hazards++;
                pipeline_stats.stalls++;
            }
        }
    }

    // Forwarding detection
    if (config.enable_forwarding && id_ex.valid) {
        // Forward from EX/MEM
        if (ex_mem.valid && ex_mem.instruction.rd != 0) {
            if (ex_mem.instruction.rd == id_ex.instruction.rs1) {
                hazards.forward_rs1 = ForwardingSource::EX_MEM;
            }
            if (ex_mem.instruction.rd == id_ex.instruction.rs2) {
                hazards.forward_rs2 = ForwardingSource::EX_MEM;
            }
        }

        // Forward from MEM/WB
        if (mem_wb.valid && mem_wb.instruction.rd != 0) {
            if (mem_wb.instruction.rd == id_ex.instruction.rs1 &&
                hazards.forward_rs1 == ForwardingSource::NONE) {
                hazards.forward_rs1 = ForwardingSource::MEM_WB;
            }
            if (mem_wb.instruction.rd == id_ex.instruction.rs2 &&
                hazards.forward_rs2 == ForwardingSource::NONE) {
                hazards.forward_rs2 = ForwardingSource::MEM_WB;
            }
        }
    }

    // Control hazard from branch misprediction
    if (branch_taken_ex) {
        hazards.flush_IF = true;
        hazards.flush_ID = true;
        pc = branch_target_ex;
        branch_taken_ex = false;
        pipeline_stats.flushes += 2;
    }

    return hazards;
}

void CPUSimulator::handleHazards(const HazardUnit& hazards) {
    if (hazards.flush_IF) {
        if_id.valid = false;
    }

    if (hazards.flush_ID) {
        id_ex.valid = false;
    }

    if (hazards.flush_EX) {
        ex_mem.valid = false;
    }

    if (hazards.stall_IF) {
        // Don't update PC, re-fetch same instruction
        pc -= 4;
    }

    // Apply forwarding
    if (hazards.forward_rs1 == ForwardingSource::EX_MEM && ex_mem.valid) {
        id_ex.rs1_value = ex_mem.alu_result;
    } else if (hazards.forward_rs1 == ForwardingSource::MEM_WB && mem_wb.valid) {
        id_ex.rs1_value = (mem_wb.instruction.type == InstructionType::LOAD) ?
                          mem_wb.memory_data : mem_wb.result;
    }

    if (hazards.forward_rs2 == ForwardingSource::EX_MEM && ex_mem.valid) {
        id_ex.rs2_value = ex_mem.alu_result;
    } else if (hazards.forward_rs2 == ForwardingSource::MEM_WB && mem_wb.valid) {
        id_ex.rs2_value = (mem_wb.instruction.type == InstructionType::LOAD) ?
                          mem_wb.memory_data : mem_wb.result;
    }
}

bool CPUSimulator::isBranch(const Instruction& instr) {
    return instr.type == InstructionType::BEQ ||
           instr.type == InstructionType::BNE ||
           instr.type == InstructionType::BLT ||
           instr.type == InstructionType::BGE ||
           instr.type == InstructionType::JUMP ||
           instr.type == InstructionType::JAL ||
           instr.type == InstructionType::JR;
}

bool CPUSimulator::isLoad(const Instruction& instr) {
    return instr.type == InstructionType::LOAD;
}

bool CPUSimulator::isStore(const Instruction& instr) {
    return instr.type == InstructionType::STORE;
}

void CPUSimulator::printStats() const {
    std::cout << "\n=== CPU Simulation Statistics ===\n\n";

    // Pipeline statistics
    std::cout << "Pipeline Performance:\n";
    std::cout << "  Total Cycles: " << pipeline_stats.cycles << "\n";
    std::cout << "  Instructions Issued: " << pipeline_stats.instructions_issued << "\n";
    std::cout << "  Instructions Completed: " << pipeline_stats.instructions_completed << "\n";
    std::cout << "  CPI: " << std::fixed << std::setprecision(3) << pipeline_stats.getCPI() << "\n";
    std::cout << "  IPC: " << std::fixed << std::setprecision(3) << pipeline_stats.getIPC() << "\n\n";

    std::cout << "Pipeline Stalls:\n";
    std::cout << "  Data Hazards: " << pipeline_stats.data_hazards << "\n";
    std::cout << "  Control Hazards: " << pipeline_stats.control_hazards << "\n";
    std::cout << "  Structural Hazards: " << pipeline_stats.structural_hazards << "\n";
    std::cout << "  Total Stalls: " << pipeline_stats.stalls << "\n";
    std::cout << "  Total Flushes: " << pipeline_stats.flushes << "\n\n";

    // Cache statistics
    const auto& l1_stats = l1_cache->getStats();
    std::cout << "L1 Cache Statistics:\n";
    std::cout << "  Accesses: " << l1_stats.accesses << "\n";
    std::cout << "  Hits: " << l1_stats.hits << "\n";
    std::cout << "  Misses: " << l1_stats.misses << "\n";
    std::cout << "  Hit Rate: " << std::fixed << std::setprecision(3)
              << (l1_stats.getHitRate() * 100) << "%\n";
    std::cout << "  Miss Rate: " << std::fixed << std::setprecision(3)
              << (l1_stats.getMissRate() * 100) << "%\n";
    std::cout << "  Writebacks: " << l1_stats.writebacks << "\n\n";

    const auto& l2_stats = l2_cache->getStats();
    std::cout << "L2 Cache Statistics:\n";
    std::cout << "  Accesses: " << l2_stats.accesses << "\n";
    std::cout << "  Hits: " << l2_stats.hits << "\n";
    std::cout << "  Misses: " << l2_stats.misses << "\n";
    std::cout << "  Hit Rate: " << std::fixed << std::setprecision(3)
              << (l2_stats.getHitRate() * 100) << "%\n";
    std::cout << "  Miss Rate: " << std::fixed << std::setprecision(3)
              << (l2_stats.getMissRate() * 100) << "%\n";
    std::cout << "  Writebacks: " << l2_stats.writebacks << "\n\n";

    // Branch prediction statistics
    const auto& branch_stats = branch_predictor->getStats();
    std::cout << "Branch Prediction:\n";
    std::cout << "  Total Predictions: " << branch_stats.total_predictions << "\n";
    std::cout << "  Correct: " << branch_stats.correct_predictions << "\n";
    std::cout << "  Incorrect: " << branch_stats.incorrect_predictions << "\n";
    std::cout << "  Accuracy: " << std::fixed << std::setprecision(3)
              << (branch_stats.getAccuracy() * 100) << "%\n";
    std::cout << "  Misprediction Rate: " << std::fixed << std::setprecision(3)
              << (branch_stats.getMispredictionRate() * 100) << "%\n";
}

void CPUSimulator::printRegisters() const {
    std::cout << "\n=== Register File ===\n";
    for (int i = 0; i < 32; i += 4) {
        std::cout << "R" << std::setw(2) << i << ": " << std::setw(10) << registers[i];
        if (i + 1 < 32) std::cout << "  R" << std::setw(2) << (i+1) << ": " << std::setw(10) << registers[i+1];
        if (i + 2 < 32) std::cout << "  R" << std::setw(2) << (i+2) << ": " << std::setw(10) << registers[i+2];
        if (i + 3 < 32) std::cout << "  R" << std::setw(2) << (i+3) << ": " << std::setw(10) << registers[i+3];
        std::cout << "\n";
    }
}
