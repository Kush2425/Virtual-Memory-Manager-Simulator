#include "vm_simulator.h"

// Create and initialize simulator
vm_simulator_t* create_simulator(int num_frames) {
    vm_simulator_t *sim = (vm_simulator_t*)malloc(sizeof(vm_simulator_t));
    
    sim->frames = (frame_t*)malloc(num_frames * sizeof(frame_t));
    sim->num_frames = num_frames;
    sim->current_time = 0;
    
    // Initialize all frames as empty
    for (int i = 0; i < num_frames; i++) {
        sim->frames[i].page_number = -1;
        sim->frames[i].last_used_time = -1;
        sim->frames[i].load_time = -1;
        sim->frames[i].valid = false;
    }
    
    // Initialize result structure
    sim->result.total_references = 0;
    sim->result.page_faults = 0;
    sim->result.page_hits = 0;
    sim->result.hit_ratio = 0.0;
    sim->result.fault_ratio = 0.0;
    sim->result.frames_used = num_frames;
    
    return sim;
}

// Free simulator memory
void destroy_simulator(vm_simulator_t *sim) {
    if (sim) {
        if (sim->frames) free(sim->frames);
        if (sim->page_sequence) free(sim->page_sequence);
        free(sim);
    }
}

// Load page reference sequence
void load_page_sequence(vm_simulator_t *sim, int *sequence, int length) {
    sim->page_sequence = (int*)malloc(length * sizeof(int));
    memcpy(sim->page_sequence, sequence, length * sizeof(int));
    sim->sequence_length = length;
}

// Reset simulator state for new algorithm
void reset_simulator(vm_simulator_t *sim) {
    sim->current_time = 0;
    
    // Clear all frames
    for (int i = 0; i < sim->num_frames; i++) {
        sim->frames[i].page_number = -1;
        sim->frames[i].last_used_time = -1;
        sim->frames[i].load_time = -1;
        sim->frames[i].valid = false;
    }
    
    // Reset statistics
    sim->result.total_references = 0;
    sim->result.page_faults = 0;
    sim->result.page_hits = 0;
    sim->result.hit_ratio = 0.0;
    sim->result.fault_ratio = 0.0;
}

// Print simulation results
void print_simulation_result(simulation_result_t *result) {
    printf("Algorithm: %s\n", result->algorithm_name);
    printf("Total References: %d\n", result->total_references);
    printf("Page Faults: %d\n", result->page_faults);
    printf("Page Hits: %d\n", result->page_hits);
    printf("Hit Ratio: %.2f%%\n", result->hit_ratio * 100);
    printf("Fault Ratio: %.2f%%\n", result->fault_ratio * 100);
    printf("Memory Frames Used: %d\n", result->frames_used);
}

// Print current memory state
void print_memory_state(vm_simulator_t *sim) {
    printf("Memory State: [");
    for (int i = 0; i < sim->num_frames; i++) {
        if (sim->frames[i].valid) {
            printf("%d", sim->frames[i].page_number);
        } else {
            printf("-");
        }
        if (i < sim->num_frames - 1) printf(" ");
    }
    printf("]\n");
}

// Helper function: Find page in memory frames
int find_page_in_frames(vm_simulator_t *sim, int page) {
    for (int i = 0; i < sim->num_frames; i++) {
        if (sim->frames[i].valid && sim->frames[i].page_number == page) {
            return i; // Return frame index
        }
    }
    return -1; // Page not found
}

// Helper function: Find empty frame
int find_empty_frame(vm_simulator_t *sim) {
    for (int i = 0; i < sim->num_frames; i++) {
        if (!sim->frames[i].valid) {
            return i;
        }
    }
    return -1; // No empty frame
}

// Helper function: Find FIFO victim (oldest loaded page)
int find_fifo_victim(vm_simulator_t *sim) {
    int oldest_time = sim->current_time;
    int victim_frame = 0;
    
    for (int i = 0; i < sim->num_frames; i++) {
        if (sim->frames[i].valid && sim->frames[i].load_time < oldest_time) {
            oldest_time = sim->frames[i].load_time;
            victim_frame = i;
        }
    }
    return victim_frame;
}

// Helper function: Find LRU victim (least recently used)
int find_lru_victim(vm_simulator_t *sim) {
    int oldest_time = sim->current_time;
    int victim_frame = 0;
    
    for (int i = 0; i < sim->num_frames; i++) {
        if (sim->frames[i].valid && sim->frames[i].last_used_time < oldest_time) {
            oldest_time = sim->frames[i].last_used_time;
            victim_frame = i;
        }
    }
    return victim_frame;
}

// Helper function: Find next use of a page in sequence
int find_next_use(vm_simulator_t *sim, int page, int start_pos) {
    for (int i = start_pos + 1; i < sim->sequence_length; i++) {
        if (sim->page_sequence[i] == page) {
            return i;
        }
    }
    return sim->sequence_length; // Never used again
}

// Helper function: Find optimal victim (used farthest in future)
int find_optimal_victim(vm_simulator_t *sim, int current_pos) {
    int farthest_use = -1;
    int victim_frame = 0;
    
    for (int i = 0; i < sim->num_frames; i++) {
        if (sim->frames[i].valid) {
            int next_use = find_next_use(sim, sim->frames[i].page_number, current_pos);
            if (next_use > farthest_use) {
                farthest_use = next_use;
                victim_frame = i;
            }
        }
    }
    return victim_frame;
}

// Generate random page sequence
void generate_random_sequence(int *sequence, int length, int max_page) {
    srand(time(NULL));
    for (int i = 0; i < length; i++) {
        sequence[i] = rand() % max_page;
    }
}

// Load sequence from file
int load_sequence_from_file(const char *filename, int *sequence) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file %s\n", filename);
        return -1;
    }
    
    int count = 0;
    int page;
    while (fscanf(file, "%d", &page) == 1 && count < MAX_SEQUENCE_LENGTH) {
        sequence[count++] = page;
    }
    
    fclose(file);
    return count;
}

// Save results to file
void save_results_to_file(const char *filename, simulation_result_t results[], int count) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot create file %s\n", filename);
        return;
    }
    
    fprintf(file, "Virtual Memory Simulation Results\n");
    fprintf(file, "=================================\n\n");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "Algorithm: %s\n", results[i].algorithm_name);
        fprintf(file, "Total References: %d\n", results[i].total_references);
        fprintf(file, "Page Faults: %d\n", results[i].page_faults);
        fprintf(file, "Page Hits: %d\n", results[i].page_hits);
        fprintf(file, "Hit Ratio: %.2f%%\n", results[i].hit_ratio * 100);
        fprintf(file, "Fault Ratio: %.2f%%\n", results[i].fault_ratio * 100);
        fprintf(file, "Memory Frames Used: %d\n\n", results[i].frames_used);
    }
    
    fclose(file);
}

// Compare algorithms and display analysis
void compare_algorithms(simulation_result_t results[], int count) {
    printf("=== Algorithm Comparison ===\n");
    printf("%-12s %-8s %-8s %-10s %-12s\n", 
           "Algorithm", "Faults", "Hits", "Hit Ratio", "Fault Ratio");
    printf("--------------------------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-12s %-8d %-8d %-9.2f%% %-11.2f%%\n",
               results[i].algorithm_name,
               results[i].page_faults,
               results[i].page_hits,
               results[i].hit_ratio * 100,
               results[i].fault_ratio * 100);
    }
    
    // Find best algorithm
    int best_algo = 0;
    for (int i = 1; i < count; i++) {
        if (results[i].hit_ratio > results[best_algo].hit_ratio) {
            best_algo = i;
        }
    }
    
    printf("\nBest performing algorithm: %s (%.2f%% hit ratio)\n",
           results[best_algo].algorithm_name,
           results[best_algo].hit_ratio * 100);
}