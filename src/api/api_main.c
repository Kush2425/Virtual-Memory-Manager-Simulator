#include "server.h"
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

static int server_running = 1;

void signal_handler(int sig) {
    printf("\nReceived signal %d, shutting down...\n", sig);
    server_running = 0;
    stop_api_server();
}

int main(int argc, char *argv[]) {
    int port = DEFAULT_PORT;
    
    // Parse command line arguments
    if (argc > 1) {
        port = atoi(argv[1]);
        if (port <= 0 || port > 65535) {
            fprintf(stderr, "Invalid port number: %s\n", argv[1]);
            return 1;
        }
    }
    
    // Set up signal handlers
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // Start server
    if (start_api_server(port) != 0) {
        return 1;
    }
    
    // Keep server running
    printf("Press Ctrl+C to stop the server...\n");
    while (server_running) {
        sleep(1);
    }
    
    return 0;
}