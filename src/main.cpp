#include "simulator/cpu_simulator.h"
#include "instruction.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <fstream>

// Helper function to create simple benchmark programs
std::vector<uint32_t> createFibonacciBenchmark() {
    std::vector<Instruction> instructions;

    // Compute first 10 Fibonacci numbers
    // R1 = n (counter), R2 = a, R3 = b, R4 = temp

    Instruction instr;

    // Initialize: R1 = 10 (count), R2 = 0, R3 = 1
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 1; instr.rs1 = 0; instr.immediate = 10;
    instructions.push_back(instr);

    instr.rd = 2; instr.rs1 = 0; instr.immediate = 0;
    instructions.push_back(instr);

    instr.rd = 3; instr.rs1 = 0; instr.immediate = 1;
    instructions.push_back(instr);

    // Loop: (PC = 12)
    // R4 = R2 + R3
    instr.type = InstructionType::ADD;
    instr.format = InstructionFormat::R_TYPE;
    instr.rd = 4; instr.rs1 = 2; instr.rs2 = 3;
    instructions.push_back(instr);

    // R2 = R3
    instr.rd = 2; instr.rs1 = 3; instr.rs2 = 0;
    instructions.push_back(instr);

    // R3 = R4
    instr.rd = 3; instr.rs1 = 4; instr.rs2 = 0;
    instructions.push_back(instr);

    // R1 = R1 - 1
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 1; instr.rs1 = 1; instr.immediate = -1;
    instructions.push_back(instr);

    // BNE R1, R0, -5 (loop back)
    instr.type = InstructionType::BNE;
    instr.rs1 = 1; instr.rs2 = 0; instr.immediate = -5;
    instructions.push_back(instr);

    // HALT
    instr.type = InstructionType::HALT;
    instr.format = InstructionFormat::HALT_TYPE;
    instructions.push_back(instr);

    // Encode instructions
    std::vector<uint32_t> encoded;
    for (const auto& inst : instructions) {
        encoded.push_back(InstructionDecoder::encode(inst));
    }

    return encoded;
}

std::vector<uint32_t> createArraySumBenchmark() {
    std::vector<Instruction> instructions;
    Instruction instr;

    // Sum array of 10 elements starting at address 1000
    // R1 = address, R2 = count, R3 = sum, R4 = temp

    // Initialize: R1 = 1000 (base address), R2 = 10 (count), R3 = 0 (sum)
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 1; instr.rs1 = 0; instr.immediate = 250; // 250 * 4 = 1000
    instructions.push_back(instr);

    instr.rd = 2; instr.rs1 = 0; instr.immediate = 10;
    instructions.push_back(instr);

    instr.rd = 3; instr.rs1 = 0; instr.immediate = 0;
    instructions.push_back(instr);

    // Loop: Load R4 from [R1]
    instr.type = InstructionType::LOAD;
    instr.rd = 4; instr.rs1 = 1; instr.immediate = 0;
    instructions.push_back(instr);

    // R3 = R3 + R4
    instr.type = InstructionType::ADD;
    instr.format = InstructionFormat::R_TYPE;
    instr.rd = 3; instr.rs1 = 3; instr.rs2 = 4;
    instructions.push_back(instr);

    // R1 = R1 + 4 (next element)
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 1; instr.rs1 = 1; instr.immediate = 4;
    instructions.push_back(instr);

    // R2 = R2 - 1
    instr.rd = 2; instr.rs1 = 2; instr.immediate = -1;
    instructions.push_back(instr);

    // BNE R2, R0, -5 (loop back)
    instr.type = InstructionType::BNE;
    instr.rs1 = 2; instr.rs2 = 0; instr.immediate = -5;
    instructions.push_back(instr);

    // HALT
    instr.type = InstructionType::HALT;
    instr.format = InstructionFormat::HALT_TYPE;
    instructions.push_back(instr);

    // Encode instructions
    std::vector<uint32_t> encoded;
    for (const auto& inst : instructions) {
        encoded.push_back(InstructionDecoder::encode(inst));
    }

    return encoded;
}

std::vector<uint32_t> createMatrixMultiplyBenchmark() {
    std::vector<Instruction> instructions;
    Instruction instr;

    // Simple 3x3 matrix multiply workload
    // More complex with nested loops

    // R1 = i (outer loop), R2 = j (middle loop), R3 = k (inner loop)
    // R4 = temp address calculations, R5 = temp values

    // Initialize counters
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 1; instr.rs1 = 0; instr.immediate = 3; // i = 3
    instructions.push_back(instr);

    // Outer loop
    instr.rd = 2; instr.rs1 = 0; instr.immediate = 3; // j = 3
    instructions.push_back(instr);

    // Middle loop
    instr.rd = 3; instr.rs1 = 0; instr.immediate = 3; // k = 3
    instructions.push_back(instr);

    // Inner loop - some arithmetic operations
    instr.type = InstructionType::ADD;
    instr.format = InstructionFormat::R_TYPE;
    instr.rd = 5; instr.rs1 = 1; instr.rs2 = 2;
    instructions.push_back(instr);

    instr.rd = 5; instr.rs1 = 5; instr.rs2 = 3;
    instructions.push_back(instr);

    instr.type = InstructionType::MUL;
    instr.rd = 5; instr.rs1 = 5; instr.rs2 = 2;
    instructions.push_back(instr);

    // Decrement k
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 3; instr.rs1 = 3; instr.immediate = -1;
    instructions.push_back(instr);

    // BNE k loop
    instr.type = InstructionType::BNE;
    instr.rs1 = 3; instr.rs2 = 0; instr.immediate = -5;
    instructions.push_back(instr);

    // Reset k
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 3; instr.rs1 = 0; instr.immediate = 3;
    instructions.push_back(instr);

    // Decrement j
    instr.rd = 2; instr.rs1 = 2; instr.immediate = -1;
    instructions.push_back(instr);

    // BNE j loop
    instr.type = InstructionType::BNE;
    instr.rs1 = 2; instr.rs2 = 0; instr.immediate = -8;
    instructions.push_back(instr);

    // Reset j
    instr.type = InstructionType::ADDI;
    instr.format = InstructionFormat::I_TYPE;
    instr.rd = 2; instr.rs1 = 0; instr.immediate = 3;
    instructions.push_back(instr);

    // Decrement i
    instr.rd = 1; instr.rs1 = 1; instr.immediate = -1;
    instructions.push_back(instr);

    // BNE i loop
    instr.type = InstructionType::BNE;
    instr.rs1 = 1; instr.rs2 = 0; instr.immediate = -11;
    instructions.push_back(instr);

    // HALT
    instr.type = InstructionType::HALT;
    instr.format = InstructionFormat::HALT_TYPE;
    instructions.push_back(instr);

    // Encode instructions
    std::vector<uint32_t> encoded;
    for (const auto& inst : instructions) {
        encoded.push_back(InstructionDecoder::encode(inst));
    }

    return encoded;
}

void runBenchmark(const std::string& name, const std::vector<uint32_t>& program,
                  const CPUConfig& config) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << "Running Benchmark: " << name << "\n";
    std::cout << std::string(60, '=') << "\n";

    CPUSimulator sim(config);
    sim.loadProgram(program);
    sim.run();

    sim.printStats();
}

void runConfigurationStudy() {
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "CACHE CONFIGURATION STUDY\n";
    std::cout << std::string(70, '=') << "\n";

    auto program = createArraySumBenchmark();

    // Test different cache sizes
    std::vector<int> cache_sizes = {8, 16, 32, 64};

    std::cout << "\nL1 Cache Size Impact:\n";
    std::cout << std::string(70, '-') << "\n";

    for (int size : cache_sizes) {
        CPUConfig config;
        config.l1_cache_size = size;

        CPUSimulator sim(config);
        sim.loadProgram(program);
        sim.run();

        const auto& stats = sim.getL1CacheStats();
        std::cout << "L1 Size: " << std::setw(3) << size << " KB  |  "
                  << "Hit Rate: " << std::fixed << std::setprecision(2)
                  << (stats.getHitRate() * 100) << "%  |  "
                  << "CPI: " << std::setprecision(3) << sim.getPipelineStats().getCPI() << "\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "=======================================================\n";
    std::cout << "    Custom CPU Simulator & Performance Analyzer\n";
    std::cout << "=======================================================\n";

    CPUConfig config;

    // Run individual benchmarks
    runBenchmark("Fibonacci Sequence", createFibonacciBenchmark(), config);
    runBenchmark("Array Sum", createArraySumBenchmark(), config);
    runBenchmark("Matrix Multiply", createMatrixMultiplyBenchmark(), config);

    // Run configuration study
    runConfigurationStudy();

    // Test different branch predictors
    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "BRANCH PREDICTOR COMPARISON\n";
    std::cout << std::string(70, '=') << "\n\n";

    auto branch_program = createMatrixMultiplyBenchmark();

    std::vector<std::pair<PredictorType, std::string>> predictors = {
        {PredictorType::ALWAYS_NOT_TAKEN, "Always Not Taken"},
        {PredictorType::ONE_BIT, "One-Bit"},
        {PredictorType::TWO_BIT, "Two-Bit Saturating"},
        {PredictorType::TWO_LEVEL, "Two-Level Adaptive"}
    };

    for (const auto& [type, name] : predictors) {
        CPUConfig pred_config;
        pred_config.predictor_type = type;

        CPUSimulator sim(pred_config);
        sim.loadProgram(branch_program);
        sim.run();

        const auto& stats = sim.getBranchStats();
        std::cout << std::setw(22) << std::left << name << " | "
                  << "Accuracy: " << std::fixed << std::setprecision(2)
                  << (stats.getAccuracy() * 100) << "%  |  "
                  << "CPI: " << std::setprecision(3) << sim.getPipelineStats().getCPI() << "\n";
    }

    std::cout << "\n" << std::string(70, '=') << "\n";
    std::cout << "Simulation Complete!\n";
    std::cout << std::string(70, '=') << "\n\n";

    return 0;
}
