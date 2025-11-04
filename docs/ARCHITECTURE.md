# Architecture Documentation

## System Overview

This CPU simulator implements a cycle-accurate model of a simplified RISC processor with modern microarchitectural features.

## Design Philosophy

The simulator prioritizes:
1. **Correctness**: Accurate modeling of pipeline behavior and hazards
2. **Modularity**: Clean separation between components
3. **Extensibility**: Easy to add new features and configurations
4. **Educational Value**: Clear code demonstrating architecture concepts

## Component Details

### 1. Instruction Set Architecture (ISA)

#### Encoding Format

**R-Type (Register):**
```
[31:26] opcode | [25:21] rd | [20:16] rs1 | [15:11] rs2 | [10:0] unused
```

**I-Type (Immediate):**
```
[31:26] opcode | [25:21] rd | [20:16] rs1 | [15:0] immediate
```

**J-Type (Jump):**
```
[31:26] opcode | [25:0] target address
```

#### Register File
- 32 general-purpose registers (R0-R31)
- R0 is hardwired to zero
- R31 typically used as link register
- 32-bit wide registers

### 2. Pipeline Implementation

#### Stage Details

**Fetch Stage:**
- Reads instruction from L1 I-cache
- Updates program counter
- Handles branch target updates
- Latency: 1 cycle (cache hit)

**Decode Stage:**
- Decodes instruction format and type
- Reads source operands from register file
- Forwards decoded information to execute
- Latency: 1 cycle

**Execute Stage:**
- Performs ALU operations
- Calculates branch targets
- Resolves branch conditions
- Applies forwarding when enabled
- Latency: 1 cycle (most ops), 3 cycles (multiply), 5 cycles (divide)

**Memory Stage:**
- Accesses L1 D-cache for loads/stores
- Handles cache misses
- Variable latency based on cache hierarchy

**Writeback Stage:**
- Writes results to register file
- Updates architectural state
- Latency: 1 cycle

### 3. Hazard Handling

#### Data Hazards

**RAW (Read-After-Write):**
- Detected in decode stage
- Resolved via forwarding when possible
- Stall for load-use hazards (1 cycle)

**Forwarding Paths:**
- EX/MEM -> EX (most recent)
- MEM/WB -> EX (one cycle old)

**Load-Use Hazard:**
```
LOAD R1, 0(R2)
ADD  R3, R1, R4    <- Stall required
```

#### Control Hazards

**Branch Resolution:**
- Branches resolved in execute stage
- Mispredict penalty: 2 cycles (flush IF and ID)
- Prediction reduces average penalty

**Branch Prediction:**
- Prediction in fetch stage
- Update in execute stage
- Separate predictor per PC

#### Structural Hazards

- Single-ported register file (read and write in different halves of cycle)
- Unified L1 cache (instruction and data access conflicts possible in real design, simplified here)

### 4. Memory Hierarchy

#### Cache Design

**General Cache Parameters:**
```
Index bits = log2(num_sets)
Offset bits = log2(block_size)
Tag bits = 32 - index_bits - offset_bits
```

**Address Breakdown:**
```
[31:tag_start] Tag | [index_end:offset_bits] Index | [offset_bits-1:0] Offset
```

**Replacement Policy (LRU):**
- Counter-based LRU implementation
- Counters increment on each access
- Accessed line reset to 0
- Victim is line with highest counter

**Write Policies:**
- Write-allocate on miss
- Write-back on eviction
- Dirty bit tracking

#### Access Latencies

| Level | Hit Latency | Miss Penalty |
|-------|-------------|--------------|
| L1 Cache | 1 cycle | + L2 access |
| L2 Cache | 10 cycles | + Memory access |
| Main Memory | 100 cycles | - |

### 5. Branch Prediction

#### Predictor Types

**Always Taken/Not Taken:**
- Simplest static predictor
- No state maintained
- Baseline for comparison

**One-Bit Predictor:**
- Single bit per entry
- Updated on each branch
- Fast to change, but unstable

**Two-Bit Saturating Counter:**
```
States: 00 (strongly not taken)
        01 (weakly not taken)
        10 (weakly taken)
        11 (strongly taken)

Predict taken if state >= 10
```

**Two-Level Adaptive:**
- Branch history register per PC
- Pattern history table indexed by (PC XOR history)
- Captures correlated branch patterns

## Performance Analysis

### Key Metrics

**CPI (Cycles Per Instruction):**
```
CPI = Total Cycles / Instructions Completed
```

Ideal CPI = 1.0 for perfect pipelining
Actual CPI > 1.0 due to hazards

**Cache Hit Rate:**
```
Hit Rate = Hits / Total Accesses
```

**Branch Prediction Accuracy:**
```
Accuracy = Correct Predictions / Total Predictions
```

### Performance Factors

1. **Pipeline Efficiency:**
   - Data hazards (forwarding vs stalls)
   - Control hazards (prediction accuracy)
   - Structural hazards (resource conflicts)

2. **Memory Performance:**
   - Cache hit rates
   - Working set size vs cache size
   - Spatial and temporal locality

3. **Branch Behavior:**
   - Branch frequency
   - Branch predictability
   - Misprediction penalty

## Implementation Notes

### Class Hierarchy

```
CPUSimulator
├── Memory
├── Cache (L1)
│   └── Cache (L2)
├── BranchPredictor
│   ├── AlwaysTakenPredictor
│   ├── OneBitPredictor
│   ├── TwoBitPredictor
│   └── TwoLevelPredictor
└── Pipeline Registers
    ├── IF_ID_Register
    ├── ID_EX_Register
    ├── EX_MEM_Register
    └── MEM_WB_Register
```

### Design Decisions

**Why 5-stage pipeline?**
- Classic RISC design, widely studied
- Good balance between complexity and performance
- Demonstrates all major hazard types

**Why write-back caches?**
- More realistic for modern processors
- Reduces memory bandwidth requirements
- Demonstrates cache coherency concepts

**Why LRU replacement?**
- Better performance than random/FIFO
- Reasonable implementation complexity
- Industry standard for comparison

## Future Enhancements

### Possible Extensions

1. **Out-of-Order Execution:**
   - Instruction window
   - Reorder buffer
   - Register renaming

2. **Superscalar Pipeline:**
   - Multiple issue
   - Functional unit parallelism
   - Dependency checking

3. **Advanced Branch Prediction:**
   - Tournament predictor
   - Gshare/Gselect
   - Return address stack

4. **Memory System:**
   - TLB simulation
   - Page table walks
   - Virtual memory

5. **Multi-core:**
   - Cache coherence protocols (MESI/MOESI)
   - Interconnect modeling
   - Shared memory

6. **Power Modeling:**
   - Dynamic power
   - Leakage power
   - Clock gating

## References

This implementation draws inspiration from:
- Hennessy & Patterson: "Computer Architecture: A Quantitative Approach"
- Patterson & Hennessy: "Computer Organization and Design"
- MIPS and RISC-V ISA specifications
