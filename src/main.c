#include "vm_simulator.h"

int main() {
    int choice;
    int num_frames, sequence_length, max_page;
    int *page_sequence;
    vm_simulator_t *simulator;
    simulation_result_t results[3]; // For FIFO, LRU, Optimal
    int result_count = 0;
    char filename[MAX_FILENAME_LENGTH];

    printf("=== Virtual Memory Manager Simulator ===\n");
    printf("Simulating FIFO, LRU, and Optimal Page Replacement Algorithms\n\n");

    while (1) {
        display_menu();
        choice = get_user_choice();

        switch (choice) {
            case 1: // Manual input simulation
                get_simulation_parameters(&num_frames, &sequence_length, &max_page);
                
                simulator = create_simulator(num_frames);
                page_sequence = (int*)malloc(sequence_length * sizeof(int));
                
                printf("\nGenerating random page sequence...\n");
                generate_random_sequence(page_sequence, sequence_length, max_page);
                
                printf("Page sequence: ");
                for (int i = 0; i < sequence_length; i++) {
                    printf("%d ", page_sequence[i]);
                }
                printf("\n\n");

                load_page_sequence(simulator, page_sequence, sequence_length);

                // Run all three algorithms
                printf("Running simulations...\n\n");
                
                // FIFO
                reset_simulator(simulator);
                results[0] = simulate_fifo(simulator);
                printf("FIFO Algorithm Results:\n");
                print_simulation_result(&results[0]);
                printf("\n");

                // LRU  
                reset_simulator(simulator);
                results[1] = simulate_lru(simulator);
                printf("LRU Algorithm Results:\n");
                print_simulation_result(&results[1]);
                printf("\n");

                // Optimal
                reset_simulator(simulator);
                results[2] = simulate_optimal(simulator);
                printf("Optimal Algorithm Results:\n");
                print_simulation_result(&results[2]);
                printf("\n");

                result_count = 3;
                compare_algorithms(results, result_count);

                free(page_sequence);
                destroy_simulator(simulator);
                break;

            case 2: // File input simulation
                printf("Enter filename for page sequence: ");
                scanf("%s", filename);
                
                page_sequence = (int*)malloc(MAX_SEQUENCE_LENGTH * sizeof(int));
                sequence_length = load_sequence_from_file(filename, page_sequence);
                
                if (sequence_length <= 0) {
                    printf("Error loading file or empty sequence!\n");
                    free(page_sequence);
                    break;
                }

                printf("Enter number of frames: ");
                scanf("%d", &num_frames);

                simulator = create_simulator(num_frames);
                load_page_sequence(simulator, page_sequence, sequence_length);

                printf("\nLoaded %d page references from file.\n", sequence_length);
                printf("Using %d memory frames.\n\n", num_frames);

                // Run all algorithms
                reset_simulator(simulator);
                results[0] = simulate_fifo(simulator);
                printf("FIFO Results:\n");
                print_simulation_result(&results[0]);

                reset_simulator(simulator);
                results[1] = simulate_lru(simulator);
                printf("\nLRU Results:\n");
                print_simulation_result(&results[1]);

                reset_simulator(simulator);
                results[2] = simulate_optimal(simulator);
                printf("\nOptimal Results:\n");
                print_simulation_result(&results[2]);

                result_count = 3;
                printf("\n");
                compare_algorithms(results, result_count);

                free(page_sequence);
                destroy_simulator(simulator);
                break;

            case 3: // Run single algorithm
                get_simulation_parameters(&num_frames, &sequence_length, &max_page);
                
                printf("\nSelect algorithm to run:\n");
                printf("1. FIFO\n2. LRU\n3. Optimal\n");
                printf("Choice: ");
                int algo_choice;
                scanf("%d", &algo_choice);

                simulator = create_simulator(num_frames);
                page_sequence = (int*)malloc(sequence_length * sizeof(int));
                generate_random_sequence(page_sequence, sequence_length, max_page);
                load_page_sequence(simulator, page_sequence, sequence_length);

                printf("\nPage sequence: ");
                for (int i = 0; i < sequence_length; i++) {
                    printf("%d ", page_sequence[i]);
                }
                printf("\n\n");

                simulation_result_t single_result;
                switch (algo_choice) {
                    case 1:
                        single_result = simulate_fifo(simulator);
                        break;
                    case 2:
                        single_result = simulate_lru(simulator);
                        break;
                    case 3:
                        single_result = simulate_optimal(simulator);
                        break;
                    default:
                        printf("Invalid choice!\n");
                        free(page_sequence);
                        destroy_simulator(simulator);
                        continue;
                }

                print_simulation_result(&single_result);
                
                free(page_sequence);
                destroy_simulator(simulator);
                break;

            case 4: // Save results to file
                if (result_count > 0) {
                    printf("Enter filename to save results: ");
                    scanf("%s", filename);
                    save_results_to_file(filename, results, result_count);
                    printf("Results saved to %s\n", filename);
                } else {
                    printf("No results to save. Run a simulation first!\n");
                }
                break;

            case 5: // Exit
                printf("Thank you for using Virtual Memory Simulator!\n");
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
        
        printf("\n");
    }

    return 0;
}

void display_menu() {
    printf("Choose an option:\n");
    printf("1. Run complete simulation (all algorithms with random data)\n");
    printf("2. Load page sequence from file\n");
    printf("3. Run single algorithm\n");
    printf("4. Save last results to file\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
}

int get_user_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

void get_simulation_parameters(int *num_frames, int *sequence_length, int *max_page) {
    printf("\nEnter simulation parameters:\n");
    printf("Number of memory frames (1-50): ");
    scanf("%d", num_frames);
    
    printf("Length of page sequence (1-500): ");
    scanf("%d", sequence_length);
    
    printf("Maximum page number (1-20): ");
    scanf("%d", max_page);
    
    // Validate inputs
    if (*num_frames < 1) *num_frames = 3;
    if (*num_frames > 50) *num_frames = 50;
    if (*sequence_length < 1) *sequence_length = 20;
    if (*sequence_length > 500) *sequence_length = 500;
    if (*max_page < 1) *max_page = 10;
    if (*max_page > 20) *max_page = 20;
    
    printf("\nUsing: %d frames, %d references, pages 0-%d\n", 
           *num_frames, *sequence_length, *max_page - 1);
}