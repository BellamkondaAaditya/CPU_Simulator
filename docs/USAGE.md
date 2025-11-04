# CPU Simulator Usage Guide

## Building the Simulator

### Requirements
- C++ compiler with C++17 support (g++ 7.0+ or clang++ 5.0+)
- Make utility

### Compilation

```bash
# Build the simulator
make

# Build with debug symbols
make debug

# Clean build files
make clean
```

## Running the Simulator

```bash
# Run with default configuration
./cpu_simulator

# Or use make
make run
```

## Architecture Overview

### Instruction Set
The simulator implements a simplified RISC instruction set with the following categories:

**Arithmetic Instructions:**
- `ADD rd, rs1, rs2` - Add two registers
- `SUB rd, rs1, rs2` - Subtract registers
- `MUL rd, rs1, rs2` - Multiply registers
- `DIV rd, rs1, rs2` - Divide registers
- `ADDI rd, rs1, imm` - Add immediate

**Logical Instructions:**
- `AND rd, rs1, rs2` - Bitwise AND
- `OR rd, rs1, rs2` - Bitwise OR
- `XOR rd, rs1, rs2` - Bitwise XOR
- `ANDI rd, rs1, imm` - AND immediate
- `ORI rd, rs1, imm` - OR immediate

**Memory Instructions:**
- `LOAD rd, offset(rs1)` - Load word from memory
- `STORE rs2, offset(rs1)` - Store word to memory

**Branch/Control Instructions:**
- `BEQ rs1, rs2, offset` - Branch if equal
- `BNE rs1, rs2, offset` - Branch if not equal
- `BLT rs1, rs2, offset` - Branch if less than
- `BGE rs1, rs2, offset` - Branch if greater or equal
- `JUMP target` - Unconditional jump
- `JAL target` - Jump and link
- `JR rs1` - Jump register

**Special:**
- `NOP` - No operation
- `HALT` - Stop execution

### Pipeline Stages

1. **Fetch (IF)**: Fetch instruction from instruction cache
2. **Decode (ID)**: Decode instruction and read registers
3. **Execute (EX)**: Perform ALU operations and branch resolution
4. **Memory (MEM)**: Access data cache for loads/stores
5. **Writeback (WB)**: Write results back to register file

### Hazard Handling

**Data Hazards:**
- Forwarding/bypassing from EX/MEM and MEM/WB stages
- Stalling for load-use hazards

**Control Hazards:**
- Branch prediction with configurable predictors
- Pipeline flushing on mispredictions

### Memory Hierarchy

**L1 Cache:**
- Default: 32 KB, 4-way set associative
- 64-byte block size
- Write-back policy
- LRU replacement

**L2 Cache:**
- Default: 256 KB, 8-way set associative
- 64-byte block size
- Write-back policy
- LRU replacement

**Main Memory:**
- Configurable size (default 1 MB)
- 100 cycle access latency

### Branch Predictors

- **Always Taken/Not Taken**: Static prediction
- **One-Bit**: Simple history-based predictor
- **Two-Bit Saturating Counter**: More stable prediction
- **Two-Level Adaptive**: Pattern-based prediction with branch history

## Configuration

Modify `CPUConfig` in `src/main.cpp` to customize:

```cpp
CPUConfig config;
config.l1_cache_size = 32;        // KB
config.l1_associativity = 4;
config.l2_cache_size = 256;       // KB
config.l2_associativity = 8;
config.predictor_type = PredictorType::TWO_BIT;
config.enable_forwarding = true;
config.enable_branch_prediction = true;
```

## Performance Metrics

The simulator reports the following metrics:

### Pipeline Performance
- Total Cycles
- Instructions Completed
- CPI (Cycles Per Instruction)
- IPC (Instructions Per Cycle)
- Pipeline stalls by type

### Cache Performance
- Hit/Miss rates for L1 and L2
- Total accesses
- Writeback count

### Branch Prediction
- Prediction accuracy
- Misprediction rate
- Total predictions

## Example Output

```
=== CPU Simulation Statistics ===

Pipeline Performance:
  Total Cycles: 156
  Instructions Issued: 89
  Instructions Completed: 89
  CPI: 1.753
  IPC: 0.571

L1 Cache Statistics:
  Accesses: 45
  Hits: 42
  Misses: 3
  Hit Rate: 93.3%

Branch Prediction:
  Total Predictions: 28
  Correct: 24
  Incorrect: 4
  Accuracy: 85.7%
```

## Benchmarks

The simulator includes three benchmark programs:

1. **Fibonacci**: Computes Fibonacci sequence
2. **Array Sum**: Sums array elements with memory access patterns
3. **Matrix Multiply**: Nested loop structure with complex control flow

## Extending the Simulator

### Adding New Instructions

1. Add instruction type to `InstructionType` enum in `instruction.h`
2. Implement encoding/decoding in `instruction.cpp`
3. Add execution logic in `cpu_simulator.cpp` execute stage

### Adding New Branch Predictors

1. Create new predictor class in `predictor/branch_predictor.h`
2. Implement `predict()` and `update()` methods
3. Add to factory function `createPredictor()`

### Creating Custom Benchmarks

Follow the pattern in `src/main.cpp`:

```cpp
std::vector<uint32_t> createMyBenchmark() {
    std::vector<Instruction> instructions;
    Instruction instr;

    // Build instruction sequence
    instr.type = InstructionType::ADDI;
    instr.rd = 1; instr.rs1 = 0; instr.immediate = 10;
    instructions.push_back(instr);

    // ... more instructions ...

    // Always end with HALT
    instr.type = InstructionType::HALT;
    instructions.push_back(instr);

    // Encode instructions
    std::vector<uint32_t> encoded;
    for (const auto& inst : instructions) {
        encoded.push_back(InstructionDecoder::encode(inst));
    }
    return encoded;
}
```
