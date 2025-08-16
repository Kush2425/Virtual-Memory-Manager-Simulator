# Virtual Memory Manager Simulator

A comprehensive C implementation of virtual memory page replacement algorithms for educational and demonstration purposes. This project simulates FIFO, LRU, and Optimal page replacement strategies with detailed performance analysis.

## 🎯 Project Overview

This simulator demonstrates how different page replacement algorithms perform under various workload conditions. It's designed as a system programming project that showcases understanding of:

- Virtual memory management concepts
- Page replacement algorithms
- Memory management strategies
- Performance analysis and optimization
- System programming in C

## 📁 Project Structure

```
virtual_memory_simulator/
├── src/                          # Source code
│   ├── main.c                   # Main program entry
│   ├── vm_simulator.h           # Header with data structures  
│   ├── vm_simulator.c           # Core simulator functions
│   └── algorithms/              # Algorithm implementations
│       ├── fifo.c              # First In, First Out
│       ├── lru.c               # Least Recently Used
│       └── optimal.c           # Optimal (Belady's algorithm)
├── data/                        # Test data and results
│   ├── test_sequences/         # Sample page sequences
│   └── results/                # Output files
├── build/                      # Compiled binaries
├── Makefile                   # Build automation
├── run.sh                     # Test runner script  
└── README.md                  # This file
```

## 🚀 Quick Start

### Prerequisites
- GCC compiler (C99 standard)
- Make utility
- Linux/macOS/Windows with WSL

### Building the Project

1. **Clone/Download** the project files
2. **Navigate** to project directory
3. **Build** using make:

```bash
# Build the project
make

# Or build and run immediately  
make run

# Create sample test files
make test-files

# Clean build files
make clean
```

### Running the Simulator

```bash
# Run the compiled program
./build/vm_simulator

# Or use the automated test runner
chmod +x run.sh
./run.sh
```

## 🔧 Features

### Core Functionality
- **Three Algorithm Implementations**: FIFO, LRU, and Optimal
- **Interactive Interface**: Menu-driven operation
- **Multiple Input Methods**: Manual parameters, file input, or random generation
- **Detailed Simulation Output**: Step-by-step memory state visualization
- **Performance Analysis**: Hit ratios, fault ratios, and comparison metrics
- **File I/O Support**: Load sequences from files and save results

### Algorithm Details

#### 1. FIFO (First In, First Out)
- Replaces the oldest page in memory
- Simple queue-based implementation
- Good for understanding basic concepts

#### 2. LRU (Least Recently Used)
- Replaces the page that hasn't been used for the longest time
- More sophisticated tracking of page access times
- Better performance than FIFO in most cases

#### 3. Optimal (Belady's Algorithm)
- Replaces the page that will be used farthest in the future
- Theoretical optimal performance (requires future knowledge)
- Used as benchmark for comparison

## 📊 Usage Examples

### Example 1: Quick Test with Random Data
```
Choose option: 1
Number of memory frames: 4
Length of page sequence: 20
Maximum page number: 8

Output shows step-by-step simulation for all three algorithms
```

### Example 2: Load from File
```
Choose option: 2
Enter filename: data/test_sequences/sequence1.txt
Enter number of frames: 3

Loads predefined sequence and runs comparison
```

### Example 3: Single Algorithm Test
```
Choose option: 3
Number of memory frames: 3
Length of page sequence: 15
Maximum page number: 6
Select algorithm: 2 (LRU)

Shows detailed LRU simulation only
```

## 📈 Sample Output

```
FIFO Algorithm Simulation:
Page | Action | Memory State
-----|--------|-------------
1    | LOAD   | [1 - -]
2    | LOAD   | [1 2 -]
3    | LOAD   | [1 2 3]
4    | REPLACE| (Replaced 1) [4 2 3]
1    | REPLACE| (Replaced 2) [4 1 3]

=== Algorithm Comparison ===
Algorithm    Faults   Hits     Hit Ratio   Fault Ratio
--------------------------------------------------------
FIFO         12       8        40.00%      60.00%
LRU          10       10       50.00%      50.00%
OPTIMAL      8        12       60.00%      40.00%

Best performing algorithm: OPTIMAL (60.00% hit ratio)
```

## 🛠️ Build Options

```bash
# Standard build
make

# Debug build with extra information
make debug

# Optimized release build  
make release

# Run memory leak check (requires valgrind)
make memcheck

# Install to system PATH
make install
```

## 📝 Input File Format

Create text files with space-separated page numbers:

```
# sequence1.txt
1 2 3 4 1 2 5 1 2 3 4 5

# sequence2.txt  
7 0 1 2 0 3 0 4 2 3 0 3 2 1 2 0 1 7 0 1
```

## 🎓 Educational Value

This project demonstrates:

### System Programming Concepts
- Memory management and allocation
- Data structure implementation
- File I/O operations
- Modular programming design

### Operating Systems Concepts  
- Virtual memory management
- Page replacement strategies
- Performance analysis
- Algorithm comparison

### Software Engineering Practices
- Clean code organization
- Comprehensive testing
- Documentation
- Build automation

## 🔍 Algorithm Analysis

### Performance Characteristics

| Algorithm | Time Complexity | Space Complexity | Practical Use |
|-----------|----------------|------------------|---------------|
| FIFO      | O(n)           | O(f)            | Simple systems |
| LRU       | O(n)           | O(f)            | General purpose |
| Optimal   | O(n²)          | O(f)            | Theoretical benchmark |

*where n = sequence length, f = number of frames*

### When to Use Each Algorithm

- **FIFO**: Simple implementation, educational purposes
- **LRU**: Good practical performance, widely used
- **Optimal**: Theoretical best case, comparison baseline

## 🧪 Testing

The project includes comprehensive testing:

### Automated Tests
```bash
./run.sh  # Runs all test cases automatically
```

### Manual Testing
- Small sequences (validate correctness)
- Large sequences (performance testing)  
- Edge cases (single frame, identical pages)
- Different frame counts (contention analysis)

### Test Cases Included
1. **sequence1.txt**: Basic functionality test
2. **sequence2.txt**: Algorithm comparison test  
3. **sequence3.txt**: High contention scenario

## 📚 Extension Possibilities

### Potential Enhancements
- **Additional Algorithms**: Clock, Second Chance, NFU
- **GUI Interface**: Visual memory state representation
- **Advanced Statistics**: Detailed timing analysis
- **Workload Generator**: More sophisticated test patterns
- **Parallel Processing**: Multi-threaded simulation
- **Real Memory Traces**: Support for actual program traces

### Advanced Features
- **Memory Hierarchy**: Multi-level memory simulation
- **Working Set**: Working set size analysis
- **Thrashing Detection**: Identify thrashing conditions
- **Adaptive Algorithms**: Dynamic algorithm selection

## 🤝 Contributing

This is an educational project perfect for:
- Students learning operating systems concepts
- System programming practice
- Algorithm implementation and analysis
- Performance optimization studies

## 📄 License

This project is created for educational purposes. Feel free to use, modify, and extend for learning and academic projects.

## 👨‍💻 Author

Created as a comprehensive system programming project demonstrating virtual memory management concepts and page replacement algorithms.

---

**Perfect for campus placements!** This project demonstrates strong understanding of:
- System programming in C
- Operating system concepts  
- Algorithm implementation and analysis
- Software engineering practices
- Performance optimization
