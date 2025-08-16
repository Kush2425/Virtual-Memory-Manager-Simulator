#include "../vm_simulator.h"

simulation_result_t simulate_lru(vm_simulator_t *sim) {
    strcpy(sim->result.algorithm_name, "LRU");
    sim->result.total_references = sim->sequence_length;
    sim->result.page_faults = 0;
    sim->result.page_hits = 0;
    
    printf("LRU Algorithm Simulation:\n");
    printf("Page | Action | Memory State\n");
    printf("-----|--------|-------------\n");
    
    for (int i = 0; i < sim->sequence_length; i++) {
        int current_page = sim->page_sequence[i];
        sim->current_time = i;
        
        // Check if page is already in memory
        int frame_index = find_page_in_frames(sim, current_page);
        
        if (frame_index != -1) {
            // Page hit - update last used time
            sim->frames[frame_index].last_used_time = sim->current_time;
            sim->result.page_hits++;
            
            printf("%-4d | HIT    | ", current_page);
            print_memory_state(sim);
        } else {
            // Page fault - need to load page
            sim->result.page_faults++;
            
            // Find empty frame first
            int empty_frame = find_empty_frame(sim);
            
            if (empty_frame != -1) {
                // Load page into empty frame
                sim->frames[empty_frame].page_number = current_page;
                sim->frames[empty_frame].last_used_time = sim->current_time;
                sim->frames[empty_frame].load_time = sim->current_time;
                sim->frames[empty_frame].valid = true;
                
                printf("%-4d | LOAD   | ", current_page);
                print_memory_state(sim);
            } else {
                // No empty frame - need to replace using LRU
                int victim_frame = find_lru_victim(sim);
                
                printf("%-4d | REPLACE| ", current_page);
                printf("(Replaced %d) ", sim->frames[victim_frame].page_number);
                
                // Replace the victim page
                sim->frames[victim_frame].page_number = current_page;
                sim->frames[victim_frame].last_used_time = sim->current_time;
                sim->frames[victim_frame].load_time = sim->current_time;
                sim->frames[victim_frame].valid = true;
                
                print_memory_state(sim);
            }
        }
    }
    
    // Calculate ratios
    sim->result.hit_ratio = (double)sim->result.page_hits / sim->result.total_references;
    sim->result.fault_ratio = (double)sim->result.page_faults / sim->result.total_references;
    
    printf("\nLRU Summary:\n");
    printf("Page Faults: %d, Page Hits: %d\n", 
           sim->result.page_faults, sim->result.page_hits);
    printf("Hit Ratio: %.2f%%, Fault Ratio: %.2f%%\n",
           sim->result.hit_ratio * 100, sim->result.fault_ratio * 100);
    
    return sim->result;
}