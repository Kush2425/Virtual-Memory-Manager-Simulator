#!/bin/bash

# File: api_test.sh
# API Testing Script for VM Simulator

API_BASE="http://localhost:8080/api"
COLORS=true

# Colors for output
if [ "$COLORS" = true ]; then
    RED='\033[0;31m'
    GREEN='\033[0;32m'
    YELLOW='\033[1;33m'
    BLUE='\033[0;34m'
    PURPLE='\033[0;35m'
    CYAN='\033[0;36m'
    NC='\033[0m' # No Color
else
    RED=''
    GREEN=''
    YELLOW=''
    BLUE=''
    PURPLE=''
    CYAN=''
    NC=''
fi

echo -e "${CYAN}🧪 VM Simulator API Test Suite${NC}"
echo -e "${CYAN}================================${NC}"
echo

# Function to print test results
print_test_result() {
    local test_name="$1"
    local status_code="$2"
    local expected="$3"
    
    if [ "$status_code" -eq "$expected" ]; then
        echo -e "${GREEN}✅ $test_name${NC}"
    else
        echo -e "${RED}❌ $test_name (Expected: $expected, Got: $status_code)${NC}"
    fi
}

# Function to make API request
make_request() {
    local method="$1"
    local endpoint="$2"
    local data="$3"
    local description="$4"
    
    echo -e "${YELLOW}Testing: $description${NC}"
    
    if [ "$method" = "GET" ]; then
        response=$(curl -s -w "%{http_code}" -o /tmp/api_response.json "$API_BASE$endpoint")
    else
        response=$(curl -s -w "%{http_code}" -o /tmp/api_response.json -X "$method" -H "Content-Type: application/json" -d "$data" "$API_BASE$endpoint")
    fi
    
    status_code="${response: -3}"
    echo "Status Code: $status_code"
    
    if [ -f "/tmp/api_response.json" ]; then
        echo "Response:"
        cat /tmp/api_response.json | python3 -m json.tool 2>/dev/null || cat /tmp/api_response.json
    fi
    
    echo
    return $status_code
}

# Wait for server to be ready
echo -e "${BLUE}⏳ Waiting for API server to be ready...${NC}"
for i in {1..10}; do
    if curl -s "$API_BASE/health" > /dev/null 2>&1; then
        echo -e "${GREEN}✅ API server is ready!${NC}"
        echo
        break
    fi
    if [ $i -eq 10 ]; then
        echo -e "${RED}❌ API server not responding after 10 attempts${NC}"
        exit 1
    fi
    sleep 1
done

# Test 1: Health Check
make_request "GET" "/health" "" "Health check endpoint"
print_test_result "Health Check" $? 200

# Test 2: Server Status
make_request "GET" "/status" "" "Server status endpoint"
print_test_result "Server Status" $? 200

# Test 3: Available Algorithms
make_request "GET" "/algorithms" "" "Available algorithms endpoint"
print_test_result "Available Algorithms" $? 200

# Test 4: Simple FIFO simulation
simple_fifo='{
  "algorithm": 0,
  "frames": 3,
  "page_sequence": [1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5],
  "workload_name": "Simple FIFO Test"
}'

make_request "POST" "/simulate" "$simple_fifo" "Simple FIFO simulation"
print_test_result "FIFO Simulation" $? 200

# Test 5: LRU simulation
lru_test='{
  "algorithm": 1,
  "frames": 4,
  "page_sequence": [7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1],
  "workload_name": "LRU Performance Test"
}'

make_request "POST" "/simulate" "$lru_test" "LRU algorithm simulation"
print_test_result "LRU Simulation" $? 200

# Test 6: Compare all algorithms
compare_all='{
  "algorithm": 3,
  "frames": 3,
  "page_sequence": [1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5],
  "workload_name": "Algorithm Comparison"
}'

make_request "POST" "/simulate" "$compare_all" "All algorithms comparison"
print_test_result "Algorithm Comparison" $? 200

# Test 7: Random sequence generation
random_test='{
  "algorithm": 3,
  "frames": 4,
  "sequence_length": 25,
  "max_page_num": 8,
  "workload_name": "Random Sequence Test"
}'

make_request "POST" "/simulate" "$random_test" "Random sequence generation"
print_test_result "Random Sequence" $? 200

# Test 8: Large sequence test
large_sequence='{
  "algorithm": 1,
  "frames": 5,
  "sequence_length": 100,
  "max_page_num": 15,
  "workload_name": "Large Sequence Performance"
}'

make_request "POST" "/simulate" "$large_sequence" "Large sequence performance test"
print_test_result "Large Sequence" $? 200

# Test 9: Edge case - Single frame
single_frame='{
  "algorithm": 0,
  "frames": 1,
  "page_sequence": [1, 2, 3, 1, 2, 3],
  "workload_name": "Single Frame Edge Case"
}'

make_request "POST" "/simulate" "$single_frame" "Single frame edge case"
print_test_result "Single Frame" $? 200

# Test 10: Error cases
echo -e "${PURPLE}Testing Error Cases:${NC}"

# Invalid JSON
make_request "POST" "/simulate" "invalid json" "Invalid JSON format"
print_test_result "Invalid JSON" $? 400

# Missing required fields
empty_request='{}'
make_request "POST" "/simulate" "$empty_request" "Empty request body"
print_test_result "Empty Request" $? 200  # Should work with defaults

# Invalid algorithm
invalid_algo='{
  "algorithm": 99,
  "frames": 3,
  "page_sequence": [1, 2, 3]
}'
make_request "POST" "/simulate" "$invalid_algo" "Invalid algorithm ID"
print_test_result "Invalid Algorithm" $? 200  # Should default to ALL

# Zero frames
zero_frames='{
  "algorithm": 0,
  "frames": 0,
  "page_sequence": [1, 2, 3]
}'
make_request "POST" "/simulate" "$zero_frames" "Zero frames"
print_test_result "Zero Frames" $? 400

# Test 11: 404 endpoint
make_request "GET" "/nonexistent" "" "Non-existent endpoint"
print_test_result "404 Endpoint" $? 404

echo -e "${CYAN}================================${NC}"
echo -e "${GREEN}🎉 API Test Suite Complete!${NC}"
echo -e "${BLUE}💡 Open http://localhost:8080 in your browser to try the web dashboard${NC}"
echo

# Performance summary
echo -e "${YELLOW}📊 Performance Summary:${NC}"
echo "- Health check: Fast response expected"
echo "- Simple simulations: < 10ms typical"
echo "- Large sequences: Response time scales with sequence length"
echo "- All algorithms: ~3x time of single algorithm"

# Cleanup
rm -f /tmp/api_response.json

echo -e "${CYAN}Ready for demo! 🚀${NC}"