#include "server.h"
#include "json_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

static struct MHD_Daemon *daemon = NULL;

int start_api_server(int port) {
    daemon = MHD_start_daemon(MHD_USE_INTERNAL_POLLING_THREAD,
                             port,
                             NULL, NULL,
                             &handle_request, NULL,
                             MHD_OPTION_END);
    
    if (daemon == NULL) {
        fprintf(stderr, "Failed to start API server on port %d\n", port);
        return 1;
    }
    
    printf("🚀 VM Simulator API server started on http://localhost:%d\n", port);
    printf("📚 API Documentation:\n");
    printf("   POST /api/simulate     - Run simulation\n");
    printf("   GET  /api/status       - Server status\n");
    printf("   GET  /api/algorithms   - Available algorithms\n");
    printf("   GET  /api/health       - Health check\n");
    printf("   GET  /                 - Web dashboard\n");
    
    return 0;
}

void stop_api_server(void) {
    if (daemon != NULL) {
        MHD_stop_daemon(daemon);
        daemon = NULL;
        printf("API server stopped.\n");
    }
}

enum MHD_Result handle_request(void *cls, struct MHD_Connection *connection,
                              const char *url, const char *method,
                              const char *version, const char *upload_data,
                              size_t *upload_data_size, void **con_cls) {
    
    // Handle CORS preflight requests
    if (strcmp(method, "OPTIONS") == 0) {
        struct MHD_Response *response = MHD_create_response_from_buffer(0, "", MHD_RESPMEM_PERSISTENT);
        MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
        MHD_add_response_header(response, "Access-Control-Allow-Methods", "GET, POST, OPTIONS");
        MHD_add_response_header(response, "Access-Control-Allow-Headers", "Content-Type");
        enum MHD_Result ret = MHD_queue_response(connection, HTTP_OK, response);
        MHD_destroy_response(response);
        return ret;
    }
    
    // Route requests
    if (strcmp(url, ENDPOINT_SIMULATE) == 0 && strcmp(method, "POST") == 0) {
        return handle_simulate(connection, upload_data, *upload_data_size);
    }
    else if (strcmp(url, ENDPOINT_STATUS) == 0 && strcmp(method, "GET") == 0) {
        return handle_status(connection);
    }
    else if (strcmp(url, ENDPOINT_ALGORITHMS) == 0 && strcmp(method, "GET") == 0) {
        return handle_algorithms(connection);
    }
    else if (strcmp(url, ENDPOINT_HEALTH) == 0 && strcmp(method, "GET") == 0) {
        return handle_health(connection);
    }
    else if (strcmp(url, "/") == 0 && strcmp(method, "GET") == 0) {
        return send_static_file(connection, "src/web/index.html");
    }
    else if (strstr(url, "/web/") == url) {
        // Serve static files from web directory
        char filepath[256];
        snprintf(filepath, sizeof(filepath), "src%s", url);
        return send_static_file(connection, filepath);
    }
    
    // 404 Not Found
    const char *error_msg = "{\"error\":\"Endpoint not found\",\"code\":404}";
    struct MHD_Response *response = MHD_create_response_from_buffer(strlen(error_msg), 
                                                                   (void*)error_msg, 
                                                                   MHD_RESPMEM_PERSISTENT);
    MHD_add_response_header(response, "Content-Type", "application/json");
    MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
    enum MHD_Result ret = MHD_queue_response(connection, HTTP_NOT_FOUND, response);
    MHD_destroy_response(response);
    return ret;
}

enum MHD_Result send_json_response(struct MHD_Connection *connection, 
                                  const char *json_str, int status_code) {
    struct MHD_Response *response = MHD_create_response_from_buffer(strlen(json_str),
                                                                   (void*)json_str,
                                                                   MHD_RESPMEM_MUST_COPY);
    MHD_add_response_header(response, "Content-Type", "application/json");
    MHD_add_response_header(response, "Access-Control-Allow-Origin", "*");
    enum MHD_Result ret = MHD_queue_response(connection, status_code, response);
    MHD_destroy_response(response);
    return ret;
}