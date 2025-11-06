
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8053
#define BUFFER_SIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    char buffer[BUFFER_SIZE];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    printf("DNS TCP Server is running on port %d...\n", PORT);

    addr_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
    if (client_socket < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) break;

        buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline

        printf("Received query: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            break;
        }

        char response[BUFFER_SIZE] = "Invalid query";

        // Check if it's an IP address (contains only digits and dots)
        struct in_addr addr;
        if (inet_aton(buffer, &addr)) {
            struct hostent *host = gethostbyaddr((const void *)&addr, sizeof(addr), AF_INET);
            if (host) {
                snprintf(response, sizeof(response), "%s", host->h_name);
            } else {
                snprintf(response, sizeof(response), "Hostname not found");
            }
        } else {
            struct hostent *host = gethostbyname(buffer);
            if (host) {
                struct in_addr **addr_list = (struct in_addr **)host->h_addr_list;
                snprintf(response, sizeof(response), "%s", inet_ntoa(*addr_list[0]));
            } else {
                snprintf(response, sizeof(response), "IP address not found");
            }
        }

        send(client_socket, response, strlen(response), 0);
    }

    close(client_socket);
    close(server_socket);
    return 0;
}
