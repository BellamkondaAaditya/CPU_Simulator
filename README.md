# Custom CPU Simulator & Performance Analyzer

## Overview

A cycle-accurate CPU simulator developed in C++ that implements a simplified RISC architecture with modern microarchitectural features including instruction pipelining, cache hierarchy, and branch prediction. This project was undertaken to explore computer architecture concepts beyond classroom learning and understand the performance characteristics of different architectural decisions.

## Technical Implementation

### Core Architecture
- **Instruction Set Architecture**: Simplified RISC design with load-store architecture
- **Pipeline Implementation**: 5-stage classic pipeline (Fetch, Decode, Execute, Memory, Write-back)
- **Pipeline Hazard Handling**:
  - Data forwarding/bypassing for data hazards
  - Branch prediction with stall management
  - Structural hazard detection

### Memory Hierarchy
- **L1 Cache**: Configurable size, associativity, and replacement policy
- **L2 Cache**: Secondary cache level with inclusive/exclusive policy options
- **Main Memory**: Simulated DRAM with realistic access latencies
- **Cache Coherency**: Basic write-through and write-back policies

### Branch Prediction
- Static branch prediction (always taken/not taken)
- Dynamic prediction with branch history table (BHT)
- Two-level adaptive predictor implementation

## Performance Analysis Features

The simulator provides detailed performance metrics including:

- **Cycles Per Instruction (CPI)**: Overall and per-instruction-type analysis
- **Cache Hit Rates**: Separate statistics for L1 and L2 caches (instruction and data)
- **Pipeline Stalls**: Breakdown by hazard type (data, control, structural)
- **Branch Prediction Accuracy**: Misprediction rates and impact on performance
- **Memory Access Patterns**: Analysis of spatial and temporal locality

## Experimental Results

Through testing various benchmark programs, I studied:

1. **Cache Size Impact**: Measured how different L1/L2 cache sizes affect hit rates and overall execution time
2. **Associativity Trade-offs**: Analyzed the performance vs. complexity trade-offs of different associativity levels
3. **Pipeline Efficiency**: Evaluated the impact of forwarding and branch prediction on pipeline utilization
4. **Workload Characteristics**: Compared performance across compute-intensive, memory-bound, and mixed workloads

## Technical Skills Demonstrated

- **C++ Programming**: Object-oriented design, template metaprogramming, performance optimization
- **Computer Architecture**: Deep understanding of microarchitectural components and their interactions
- **Performance Analysis**: Systematic evaluation methodology and statistical analysis of results
- **Software Engineering**: Modular design, debugging complex state machines, version control with Git

## Repository Structure

```
.
├── src/
│   ├── pipeline/        # Pipeline stage implementations
│   ├── memory/          # Cache and memory hierarchy
│   ├── predictor/       # Branch prediction algorithms
│   └── simulator/       # Main simulator engine
├── benchmarks/          # Test programs and workloads
├── docs/                # Documentation and analysis reports
└── results/             # Performance data and visualizations
```

## Building and Running

*Note: This is an educational project developed as part of independent study in computer architecture. The simulator prioritizes correctness and educational value over raw simulation speed.*

## Future Enhancements

- Out-of-order execution capability
- Speculative execution with reorder buffer
- More sophisticated branch predictors (gshare, tournament)
- Multi-core simulation with cache coherence protocols
- Power consumption modeling

## Learning Outcomes

This project significantly deepened my understanding of:
- The complexity of modern processor design
- Performance bottlenecks in real-world applications
- Trade-offs between hardware complexity and performance gains
- The importance of memory hierarchy in overall system performance

---

*Developed as a personal project to explore advanced computer architecture concepts beyond classroom curriculum*
