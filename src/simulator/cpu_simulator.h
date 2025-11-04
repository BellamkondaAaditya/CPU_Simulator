#ifndef CPU_SIMULATOR_H
#define CPU_SIMULATOR_H

#include "../instruction.h"
#include "../pipeline/pipeline.h"
#include "../memory/memory.h"
#include "../memory/cache.h"
#include "../predictor/branch_predictor.h"
#include <array>
#include <memory>
#include <vector>

// CPU Configuration
struct CPUConfig {
    // Cache configuration
    int l1_cache_size;      // KB
    int l1_block_size;      // bytes
    int l1_associativity;

    int l2_cache_size;      // KB
    int l2_block_size;      // bytes
    int l2_associativity;

    // Memory
    int memory_size;        // bytes

    // Branch predictor
    PredictorType predictor_type;
    int predictor_table_size;

    // Pipeline
    bool enable_forwarding;
    bool enable_branch_prediction;

    // Default configuration
    CPUConfig() : l1_cache_size(32), l1_block_size(64), l1_associativity(4),
                  l2_cache_size(256), l2_block_size(64), l2_associativity(8),
                  memory_size(1024 * 1024), // 1 MB
                  predictor_type(PredictorType::TWO_BIT),
                  predictor_table_size(256),
                  enable_forwarding(true),
                  enable_branch_prediction(true) {}
};

// Main CPU Simulator class
class CPUSimulator {
public:
    CPUSimulator(const CPUConfig& config = CPUConfig());
    ~CPUSimulator();

    // Load program into memory
    void loadProgram(const std::vector<uint32_t>& instructions);

    // Run simulation
    void run(int max_cycles = -1);
    void step(); // Execute one cycle

    // Reset CPU state
    void reset();

    // Get statistics
    const PipelineStats& getPipelineStats() const { return pipeline_stats; }
    const CacheStats& getL1CacheStats() const { return l1_cache->getStats(); }
    const CacheStats& getL2CacheStats() const { return l2_cache->getStats(); }
    const BranchStats& getBranchStats() const { return branch_predictor->getStats(); }

    // Debug
    void printStats() const;
    void printRegisters() const;

    bool isHalted() const { return halted; }

private:
    // Configuration
    CPUConfig config;

    // Register file (32 general-purpose registers)
    std::array<int32_t, 32> registers;

    // Program counter
    uint32_t pc;

    // Pipeline registers
    IF_ID_Register if_id;
    ID_EX_Register id_ex;
    EX_MEM_Register ex_mem;
    MEM_WB_Register mem_wb;

    // Memory hierarchy
    std::unique_ptr<Memory> memory;
    std::unique_ptr<Cache> l1_cache;
    std::unique_ptr<Cache> l2_cache;

    // Branch predictor
    std::unique_ptr<BranchPredictor> branch_predictor;

    // Statistics
    PipelineStats pipeline_stats;

    // CPU state
    bool halted;
    bool branch_taken_ex;
    uint32_t branch_target_ex;

    // Pipeline stages
    void fetch();
    void decode();
    void execute();
    void memory_access();
    void writeback();

    // Hazard detection and forwarding
    HazardUnit detectHazards();
    void handleHazards(const HazardUnit& hazards);

    // Helper methods
    bool isBranch(const Instruction& instr);
    bool isLoad(const Instruction& instr);
    bool isStore(const Instruction& instr);
    bool hasDataDependency(int rs, const Instruction& producer);
};

#endif // CPU_SIMULATOR_H
