#ifndef SERVER_H
#define SERVER_H

#include <microhttpd.h>
#include <cjson/cjson.h>
#include "../vm_simulator.h"

// HTTP status codes
#define HTTP_OK 200
#define HTTP_BAD_REQUEST 400
#define HTTP_NOT_FOUND 404
#define HTTP_INTERNAL_ERROR 500

// API endpoints
#define ENDPOINT_SIMULATE "/api/simulate"
#define ENDPOINT_STATUS "/api/status"
#define ENDPOINT_ALGORITHMS "/api/algorithms"
#define ENDPOINT_HEALTH "/api/health"

// Server configuration
#define DEFAULT_PORT 8080
#define MAX_REQUEST_SIZE 1024 * 1024  // 1MB

// Request/Response structures
typedef struct {
    char *data;
    size_t size;
    size_t pos;
} APIResponse;

typedef struct {
    int algorithm_type;     // 0=FIFO, 1=LRU, 2=OPTIMAL, 3=ALL
    int num_frames;
    int *page_sequence;
    int sequence_length;
    int max_page_num;
    char *workload_name;
} SimulationRequest;

typedef struct {
    int page_faults;
    int page_hits;
    double hit_ratio;
    double fault_ratio;
    char *algorithm_name;
    char *detailed_steps;
    double execution_time_ms;
} SimulationResult;

// Function declarations
int start_api_server(int port);
void stop_api_server(void);
enum MHD_Result handle_request(void *cls, struct MHD_Connection *connection,
                              const char *url, const char *method,
                              const char *version, const char *upload_data,
                              size_t *upload_data_size, void **con_cls);

// Handler functions
enum MHD_Result handle_simulate(struct MHD_Connection *connection,
                               const char *upload_data, size_t upload_data_size);
enum MHD_Result handle_status(struct MHD_Connection *connection);
enum MHD_Result handle_algorithms(struct MHD_Connection *connection);
enum MHD_Result handle_health(struct MHD_Connection *connection);
enum MHD_Result send_static_file(struct MHD_Connection *connection, const char *filename);

// Utility functions
SimulationRequest* parse_simulation_request(const char *json_str);
char* create_simulation_response(SimulationResult *results, int num_results);
void free_simulation_request(SimulationRequest *req);
void free_simulation_result(SimulationResult *result);

#endif // SERVER_H