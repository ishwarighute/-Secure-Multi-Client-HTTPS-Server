#ifndef SERVER_SOCKET_H
#define SERVER_SOCKET_H

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET socket_t;
#else
#include <sys/types.h>
#include <sys/socket.h>
typedef int socket_t;
#endif

/* Initialize socket networking */
int initialize_socket_system(void);

/* Create and configure server socket */
socket_t create_server_socket(void);

/* Close server socket */
void close_server_socket(socket_t server_socket);

/* Clean up socket networking */
void cleanup_socket_system(void);

#endif