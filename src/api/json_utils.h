#ifndef JSON_UTILS_H
#define JSON_UTILS_H

#include <cjson/cjson.h>

// JSON parsing utilities
cJSON* parse_json_string(const char *json_str);
char* json_to_string(cJSON *json);
int get_json_int(cJSON *json, const char *key, int default_value);
char* get_json_string(cJSON *json, const char *key);
int* get_json_int_array(cJSON *json, const char *key, int *array_size);

// JSON creation utilities
cJSON* create_error_response(const char *error_message, int error_code);
cJSON* create_success_response(const char *message);
cJSON* create_simulation_response_json(SimulationResult *results, int num_results);

#endif // JSON_UTILS_H