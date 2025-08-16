// File: src/api/json_utils.c

#include "json_utils.h"
#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// JSON parsing utilities
cJSON* parse_json_string(const char *json_str) {
    cJSON *json = cJSON_Parse(json_str);
    if (json == NULL) {
        const char *error_ptr = cJSON_GetErrorPtr();
        if (error_ptr != NULL) {
            fprintf(stderr, "JSON Parse Error: %s\n", error_ptr);
        }
    }
    return json;
}

char* json_to_string(cJSON *json) {
    return cJSON_Print(json);
}

int get_json_int(cJSON *json, const char *key, int default_value) {
    cJSON *item = cJSON_GetObjectItem(json, key);
    if (cJSON_IsNumber(item)) {
        return item->valueint;
    }
    return default_value;
}

char* get_json_string(cJSON *json, const char *key) {
    cJSON *item = cJSON_GetObjectItem(json, key);
    if (cJSON_IsString(item)) {
        return strdup(item->valuestring);
    }
    return NULL;
}

int* get_json_int_array(cJSON *json, const char *key, int *array_size) {
    cJSON *array = cJSON_GetObjectItem(json, key);
    if (!cJSON_IsArray(array)) {
        *array_size = 0;
        return NULL;
    }
    
    int size = cJSON_GetArraySize(array);
    int *result = malloc(size * sizeof(int));
    
    for (int i = 0; i < size; i++) {
        cJSON *item = cJSON_GetArrayItem(array, i);
        if (cJSON_IsNumber(item)) {
            result[i] = item->valueint;
        } else {
            result[i] = 0;
        }
    }
    
    *array_size = size;
    return result;
}

// JSON creation utilities
cJSON* create_error_response(const char *error_message, int error_code) {
    cJSON *json = cJSON_CreateObject();
    cJSON *error = cJSON_CreateString(error_message);
    cJSON *code = cJSON_CreateNumber(error_code);
    cJSON *timestamp = cJSON_CreateNumber(time(NULL));
    
    cJSON_AddItemToObject(json, "error", error);
    cJSON_AddItemToObject(json, "code", code);
    cJSON_AddItemToObject(json, "timestamp", timestamp);
    
    return json;
}

cJSON* create_success_response(const char *message) {
    cJSON *json = cJSON_CreateObject();
    cJSON *success = cJSON_CreateString(message);
    cJSON *timestamp = cJSON_CreateNumber(time(NULL));
    
    cJSON_AddItemToObject(json, "message", success);
    cJSON_AddItemToObject(json, "timestamp", timestamp);
    
    return json;
}

cJSON* create_simulation_response_json(SimulationResult *results, int num_results) {
    cJSON *json = cJSON_CreateObject();
    cJSON *results_array = cJSON_CreateArray();
    
    // Add metadata
    cJSON *metadata = cJSON_CreateObject();
    cJSON_AddItemToObject(metadata, "algorithm_count", cJSON_CreateNumber(num_results));
    cJSON_AddItemToObject(metadata, "timestamp", cJSON_CreateNumber(time(NULL)));
    cJSON_AddItemToObject(json, "metadata", metadata);
    
    // Add results
    for (int i = 0; i < num_results; i++) {
        cJSON *result_obj = cJSON_CreateObject();
        
        cJSON_AddItemToObject(result_obj, "algorithm", cJSON_CreateString(results[i].algorithm_name));
        cJSON_AddItemToObject(result_obj, "page_faults", cJSON_CreateNumber(results[i].page_faults));
        cJSON_AddItemToObject(result_obj, "page_hits", cJSON_CreateNumber(results[i].page_hits));
        cJSON_AddItemToObject(result_obj, "hit_ratio", cJSON_CreateNumber(results[i].hit_ratio));
        cJSON_AddItemToObject(result_obj, "fault_ratio", cJSON_CreateNumber(results[i].fault_ratio));
        cJSON_AddItemToObject(result_obj, "execution_time_ms", cJSON_CreateNumber(results[i].execution_time_ms));
        
        if (results[i].detailed_steps != NULL) {
            cJSON_AddItemToObject(result_obj, "detailed_steps", cJSON_CreateString(results[i].detailed_steps));
        }
        
        cJSON_AddItemToArray(results_array, result_obj);
    }
    
    cJSON_AddItemToObject(json, "results", results_array);
    
    // Add summary if multiple algorithms
    if (num_results > 1) {
        cJSON *summary = cJSON_CreateObject();
        
        // Find best performing algorithm
        int best_idx = 0;
        for (int i = 1; i < num_results; i++) {
            if (results[i].hit_ratio > results[best_idx].hit_ratio) {
                best_idx = i;
            }
        }
        
        cJSON_AddItemToObject(summary, "best_algorithm", cJSON_CreateString(results[best_idx].algorithm_name));
        cJSON_AddItemToObject(summary, "best_hit_ratio", cJSON_CreateNumber(results[best_idx].hit_ratio));
        cJSON_AddItemToObject(json, "summary", summary);
    }
    
    return json;
}

// Request parsing functions
SimulationRequest* parse_simulation_request(const char *json_str) {
    cJSON *json = parse_json_string(json_str);
    if (json == NULL) {
        return NULL;
    }
    
    SimulationRequest *req = malloc(sizeof(SimulationRequest));
    memset(req, 0, sizeof(SimulationRequest));
    
    // Parse algorithm type
    req->algorithm_type = get_json_int(json, "algorithm", 3); // Default to ALL
    
    // Parse number of frames
    req->num_frames = get_json_int(json, "frames", 3);
    
    // Parse max page number (for random generation)
    req->max_page_num = get_json_int(json, "max_page_num", 10);
    
    // Parse workload name (optional)
    req->workload_name = get_json_string(json, "workload_name");
    
    // Parse page sequence
    cJSON *sequence = cJSON_GetObjectItem(json, "page_sequence");
    if (cJSON_IsArray(sequence)) {
        // Use provided sequence
        req->page_sequence = get_json_int_array(json, "page_sequence", &req->sequence_length);
    } else {
        // Generate random sequence
        int length = get_json_int(json, "sequence_length", 20);
        req->sequence_length = length;
        req->page_sequence = malloc(length * sizeof(int));
        
        // Simple random sequence generation
        srand(time(NULL));
        for (int i = 0; i < length; i++) {
            req->page_sequence[i] = rand() % req->max_page_num + 1;
        }
    }
    
    cJSON_Delete(json);
    return req;
}

char* create_simulation_response(SimulationResult *results, int num_results) {
    cJSON *json = create_simulation_response_json(results, num_results);
    char *json_str = json_to_string(json);
    cJSON_Delete(json);
    return json_str;
}

// Memory cleanup functions
void free_simulation_request(SimulationRequest *req) {
    if (req == NULL) return;
    
    if (req->page_sequence) {
        free(req->page_sequence);
    }
    if (req->workload_name) {
        free(req->workload_name);
    }
    free(req);
}

void free_simulation_result(SimulationResult *result) {
    if (result == NULL) return;
    
    if (result->algorithm_name) {
        free(result->algorithm_name);
    }
    if (result->detailed_steps) {
        free(result->detailed_steps);
    }
}