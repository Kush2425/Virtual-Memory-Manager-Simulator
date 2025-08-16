#ifndef VM_SIMULATOR_H
#define VM_SIMULATOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

// Configuration constants
#define MAX_PAGES 1000
#define MAX_FRAMES 100
#define MAX_SEQUENCE_LENGTH 1000
#define MAX_FILENAME_LENGTH 256

// Algorithm types
typedef enum {
    FIFO = 1,
    LRU = 2,
    OPTIMAL = 3
} algorithm_type;

// Structure to represent a page in memory frame
typedef struct {
    int page_number;
    int last_used_time;    // For LRU algorithm
    int load_time;         // For FIFO algorithm
    bool valid;            // Whether frame contains valid page
} frame_t;

// Structure to store simulation results
typedef struct {
    char algorithm_name[20];
    int total_references;
    int page_faults;
    int page_hits;
    double hit_ratio;
    double fault_ratio;
    int frames_used;
} simulation_result_t;

// Structure for the virtual memory simulator
typedef struct {
    frame_t *frames;           // Array of memory frames
    int num_frames;           // Number of available frames
    int *page_sequence;       // Input page reference sequence
    int sequence_length;      // Length of page sequence
    int current_time;         // Current time counter
    simulation_result_t result; // Results of simulation
} vm_simulator_t;

// Core simulator functions
vm_simulator_t* create_simulator(int num_frames);
void destroy_simulator(vm_simulator_t *sim);
void load_page_sequence(vm_simulator_t *sim, int *sequence, int length);
void reset_simulator(vm_simulator_t *sim);
void print_simulation_result(simulation_result_t *result);
void print_memory_state(vm_simulator_t *sim);

// Page replacement algorithms
simulation_result_t simulate_fifo(vm_simulator_t *sim);
simulation_result_t simulate_lru(vm_simulator_t *sim);
simulation_result_t simulate_optimal(vm_simulator_t *sim);

// Utility functions
void generate_random_sequence(int *sequence, int length, int max_page);
int load_sequence_from_file(const char *filename, int *sequence);
void save_results_to_file(const char *filename, simulation_result_t results[], int count);
void compare_algorithms(simulation_result_t results[], int count);

// Helper functions for algorithms
int find_page_in_frames(vm_simulator_t *sim, int page);
int find_empty_frame(vm_simulator_t *sim);
int find_fifo_victim(vm_simulator_t *sim);
int find_lru_victim(vm_simulator_t *sim);
int find_optimal_victim(vm_simulator_t *sim, int current_pos);
int find_next_use(vm_simulator_t *sim, int page, int start_pos);

// Input/Output functions
void display_menu();
int get_user_choice();
void get_simulation_parameters(int *num_frames, int *sequence_length, int *max_page);
void display_algorithm_comparison(simulation_result_t results[], int count);

#endif // VM_SIMULATOR_H