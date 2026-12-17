#ifndef THREAD_HANDLER_H
#define THREAD_HANDLER_H

#include <openssl/ssl.h>
#include "server_socket.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#endif

typedef struct
{
    socket_t client_socket;
    SSL_CTX *ssl_context;
} ClientData;

#ifdef _WIN32
DWORD WINAPI client_thread(LPVOID arg);
#else
void *client_thread(void *arg);
#endif

#endif