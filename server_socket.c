#include <stdio.h>
#include <string.h>

#include "server_socket.h"
#include "config.h"

int initialize_socket_system(void)
{
#ifdef _WIN32
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        printf("Winsock initialization failed.\n");
        return 0;
    }
#endif

    return 1;
}

socket_t create_server_socket(void)
{
    socket_t server_socket;
    struct sockaddr_in server_address;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

#ifdef _WIN32
    if (server_socket == INVALID_SOCKET)
#else
    if (server_socket < 0)
#endif
    {
        printf("Socket creation failed.\n");
        return (socket_t)-1;
    }

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(SERVER_PORT);

    if (bind(server_socket,
             (struct sockaddr *)&server_address,
             sizeof(server_address)) < 0)
    {
        printf("Socket binding failed.\n");
        close_server_socket(server_socket);
        return (socket_t)-1;
    }

    if (listen(server_socket, BACKLOG) < 0)
    {
        printf("Socket listening failed.\n");
        close_server_socket(server_socket);
        return (socket_t)-1;
    }

    printf("HTTPS server listening on port %d.\n", SERVER_PORT);

    return server_socket;
}

void close_server_socket(socket_t server_socket)
{
#ifdef _WIN32
    closesocket(server_socket);
#else
    close(server_socket);
#endif
}

void cleanup_socket_system(void)
{
#ifdef _WIN32
    WSACleanup();
#endif
}