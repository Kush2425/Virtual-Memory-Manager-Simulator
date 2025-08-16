#include "server.h"
#include "json_utils.h"
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// Include your algorithm functions
extern int simulate_fifo(int *pages, int n, int frames, PageFrame *memory, int *faults, int *hits);
extern int simulate_lru(int *pages, int n, int frames, PageFrame *memory, int *faults, int *hits);
extern int simulate_optimal(int *pages, int n, int frames, PageFrame *memory, int *faults, int *hits);

enum MHD_Result handle_simulate(struct MHD_Connection *connection,
                               const char *upload_data, size_t upload_data_size) {
    if (upload_data_size == 0) {
        const char *error = "{\"error\":\"Request body is required\",\"code\":400}";
        return send_json_response(connection, error, HTTP_BAD_REQUEST);
    }
    
    // Parse JSON request
    SimulationRequest *req = parse_simulation_request(upload_data);
    if (req == NULL) {
        const char *error = "{\"error\":\"Invalid JSON format\",\"code\":400}";
        return send_json_response(connection, error, HTTP_BAD_REQUEST);
    }
    
    // Validate request
    if (req->num_frames <= 0 || req->sequence_length <= 0) {
        free_simulation_request(req);
        const char *error = "{\"error\":\"Invalid parameters: frames and sequence length must be > 0\",\"code\":400}";
        return send_json_response(connection, error, HTTP_BAD_REQUEST);
    }
    
    // Run simulation(s)
    SimulationResult results[3];
    int num_results = 0;
    
    clock_t start_time = clock();
    
    if (req->algorithm_type == 3) { // ALL algorithms
        // Run FIFO
        results[0].algorithm_name = strdup("FIFO");
        PageFrame *memory = calloc(req->num_frames, sizeof(PageFrame));
        simulate_fifo(req->page_sequence, req->sequence_length, req->num_frames, 
                     memory, &results[0].page_faults, &results[0].page_hits);
        results[0].hit_ratio = (double)results[0].page_hits / req->sequence_length * 100;
        results[0].fault_ratio = (double)results[0].page_faults / req->sequence_length * 100;
        free(memory);
        
        // Run LRU
        results[1].algorithm_name = strdup("LRU");
        memory = calloc(req->num_frames, sizeof(PageFrame));
        simulate_lru(req->page_sequence, req->sequence_length, req->num_frames,
                    memory, &results[1].page_faults, &results[1].page_hits);
        results[1].hit_ratio = (double)results[1].page_hits / req->sequence_length * 100;
        results[1].fault_ratio = (double)results[1].page_faults / req->sequence_length * 100;
        free(memory);
        
        // Run Optimal
        results[2].algorithm_name = strdup("OPTIMAL");
        memory = calloc(req->num_frames, sizeof(PageFrame));
        simulate_optimal(req->page_sequence, req->sequence_length, req->num_frames,
                        memory, &results[2].page_faults, &results[2].page_hits);
        results[2].hit_ratio = (double)results[2].page_hits / req->sequence_length * 100;
        results[2].fault_ratio = (double)results[2].page_faults / req->sequence_length * 100;
        free(memory);
        
        num_results = 3;
    } else {
        // Run single algorithm
        PageFrame *memory = calloc(req->num_frames, sizeof(PageFrame));
        
        switch (req->algorithm_type) {
            case 0: // FIFO
                results[0].algorithm_name = strdup("FIFO");
                simulate_fifo(req->page_sequence, req->sequence_length, req->num_frames,
                             memory, &results[0].page_faults, &results[0].page_hits);
                break;
            case 1: // LRU
                results[0].algorithm_name = strdup("LRU");
                simulate_lru(req->page_sequence, req->sequence_length, req->num_frames,
                            memory, &results[0].page_faults, &results[0].page_hits);
                break;
            case 2: // OPTIMAL
                results[0].algorithm_name = strdup("OPTIMAL");
                simulate_optimal(req->page_sequence, req->sequence_length, req->num_frames,
                                memory, &results[0].page_faults, &results[0].page_hits);
                break;
        }
        
        results[0].hit_ratio = (double)results[0].page_hits / req->sequence_length * 100;
        results[0].fault_ratio = (double)results[0].page_faults / req->sequence_length * 100;
        free(memory);
        num_results = 1;
    }
    
    clock_t end_time = clock();
    double execution_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC * 1000; // ms
    
    // Set execution time for all results
    for (int i = 0; i < num_results; i++) {
        results[i].execution_time_ms = execution_time;
    }
    
    // Create JSON response
    char *response_json = create_simulation_response(results, num_results);
    
    // Send response
    enum MHD_Result ret = send_json_response(connection, response_json, HTTP_OK);
    
    // Cleanup
    free(response_json);
    free_simulation_request(req);
    for (int i = 0; i < num_results; i++) {
        free_simulation_result(&results[i]);
    }
    
    return ret;
}

enum MHD_Result handle_status(struct MHD_Connection *connection) {
    cJSON *json = cJSON_CreateObject();
    cJSON *status = cJSON_CreateString("running");
    cJSON *version = cJSON_CreateString("1.0.0");
    cJSON *uptime = cJSON_CreateNumber(time(NULL)); // Simple uptime
    
    cJSON_AddItemToObject(json, "status", status);
    cJSON_AddItemToObject(json, "version", version);
    cJSON_AddItemToObject(json, "timestamp", uptime);
    
    char *json_str = cJSON_Print(json);
    enum MHD_Result ret = send_json_response(connection, json_str, HTTP_OK);
    
    free(json_str);
    cJSON_Delete(json);
    return ret;
}

enum MHD_Result handle_algorithms(struct MHD_Connection *connection) {
    const char *algorithms_json = 
        "{"
        "\"algorithms\": ["
            "{"
                "\"id\": 0,"
                "\"name\": \"FIFO\","
                "\"description\": \"First In, First Out - replaces oldest page\","
                "\"complexity\": \"O(n)\","
                "\"use_case\": \"Simple implementation, educational purposes\""
            "},"
            "{"
                "\"id\": 1,"
                "\"name\": \"LRU\","
                "\"description\": \"Least Recently Used - replaces least recently accessed page\","
                "\"complexity\": \"O(n)\","
                "\"use_case\": \"Good practical performance, widely used\""
            "},"
            "{"
                "\"id\": 2,"
                "\"name\": \"OPTIMAL\","
                "\"description\": \"Belady's optimal algorithm - replaces page used farthest in future\","
                "\"complexity\": \"O(n²)\","
                "\"use_case\": \"Theoretical benchmark, requires future knowledge\""
            "},"
            "{"
                "\"id\": 3,"
                "\"name\": \"ALL\","
                "\"description\": \"Run all algorithms and compare results\","
                "\"complexity\": \"O(n²)\","
                "\"use_case\": \"Performance comparison and analysis\""
            "}"
        "]"
        "}";
    
    return send_json_response(connection, algorithms_json, HTTP_OK);
}

enum MHD_Result handle_health(struct MHD_Connection *connection) {
    const char *health_json = "{\"status\":\"healthy\",\"timestamp\":" "%.0f" "}";
    char response[256];
    snprintf(response, sizeof(response), health_json, (double)time(NULL));
    
    return send_json_response(connection, response, HTTP_OK);
}

enum MHD_Result send_static_file(struct MHD_Connection *connection, const char *filename) {
    struct stat file_stat;
    if (stat(filename, &file_stat) != 0) {
        const char *error = "{\"error\":\"File not found\",\"code\":404}";
        return send_json_response(connection, error, HTTP_NOT_FOUND);
    }
    
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        const char *error = "{\"error\":\"Cannot open file\",\"code\":500}";
        return send_json_response(connection, error, HTTP_INTERNAL_ERROR);
    }
    
    struct MHD_Response *response = MHD_create_response_from_fd(file_stat.st_size, fd);
    
    // Set content type based on file extension
    const char *ext = strrchr(filename, '.');
    if (ext) {
        if (strcmp(ext, ".html") == 0) {
            MHD_add_response_header(response, "Content-Type", "text/html");
        } else if (strcmp(ext, ".css") == 0) {
            MHD_add_response_header(response, "Content-Type", "text/css");
        } else if (strcmp(ext, ".js") == 0) {
            MHD_add_response_header(response, "Content-Type", "application/javascript");
        }
    }
    
    MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
    enum MHD_Result ret = MHD_queue_response(connection, HTTP_OK, response);
    MHD_destroy_response(response);
    
    return ret;
}