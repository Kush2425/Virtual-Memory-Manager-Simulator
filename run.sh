#!/bin/bash

# Virtual Memory Simulator Test Runner
# This script automates testing of the VM simulator

echo "=== Virtual Memory Simulator Test Runner ==="

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

# Check if build directory exists
if [ ! -d "build" ]; then
    print_status "Creating build directory..."
    mkdir -p build
fi

# Build the project
print_status "Building the project..."
if make clean && make; then
    print_success "Build completed successfully!"
else
    print_error "Build failed!"
    exit 1
fi

# Create test data if it doesn't exist
if [ ! -d "data/test_sequences" ]; then
    print_status "Creating test data..."
    make test-files
    print_success "Test data created!"
fi

# Function to run a single test
run_test() {
    local test_name="$1"
    local sequence_file="$2"
    local frames="$3"
    
    print_status "Running test: $test_name"
    echo "Frames: $frames, Sequence file: $sequence_file"
    echo "=========================================="
    
    # Create input for the program
    echo -e "2\n$sequence_file\n$frames\n5" | ./build/vm_simulator
    
    echo ""
    echo "=========================================="
    print_success "Test $test_name completed!"
    echo ""
}

# Test cases
print_status "Starting automated tests..."
echo ""

# Test 1: Small sequence with 3 frames
run_test "Small Sequence (3 frames)" "data/test_sequences/sequence1.txt" "3"

# Test 2: Medium sequence with 4 frames  
run_test "Medium Sequence (4 frames)" "data/test_sequences/sequence2.txt" "4"

# Test 3: Larger sequence with 2 frames (more page faults)
run_test "High Contention (2 frames)" "data/test_sequences/sequence3.txt" "2"

# Generate and run random test
print_status "Running random sequence test..."
echo "=========================================="
echo -e "1\n4\n15\n8\n5" | ./build/vm_simulator
echo "=========================================="
print_success "Random test completed!"

# Performance comparison test
print_status "Running performance comparison..."
echo ""
echo "This test will run all algorithms with the same data for comparison:"
echo -e "2\ndata/test_sequences/sequence2.txt\n3\n5" | ./build/vm_simulator

print_success "All tests completed!"
echo ""
print_status "Summary:"
echo "1. Small sequence test - demonstrates basic functionality"
echo "2. Medium sequence test - shows algorithm differences"  
echo "3. High contention test - emphasizes replacement strategies"
echo "4. Random test - validates with generated data"
echo "5. Performance comparison - direct algorithm comparison"
echo ""
print_success "Virtual Memory Simulator testing complete!"

# Optional: Run memory check if valgrind is available
if command -v valgrind &> /dev/null; then
    echo ""
    print_status "Valgrind is available. Run memory check? (y/n)"
    read -n 1 -r
    echo ""
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        print_status "Running memory leak check..."
        echo -e "1\n3\n10\n5\n5" | valgrind --leak-check=full --show-leak-kinds=all ./build/vm_simulator
        print_success "Memory check completed!"
    fi
else
    print_warning "Valgrind not found - skipping memory leak check"
fi

echo ""
print_success "Script execution complete!"