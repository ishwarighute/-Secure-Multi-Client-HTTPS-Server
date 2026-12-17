#include <stdio.h>
#include <stdlib.h>

#include "thread_handler.h"
#include "client_handler.h"

#ifdef _WIN32

DWORD WINAPI client_thread(LPVOID arg)

#else

void *client_thread(void *arg)

#endif
{
    ClientData *data = (ClientData *)arg;

    socket_t client_socket = data->client_socket;
    SSL_CTX *ssl_context = data->ssl_context;

    free(data);

    SSL *ssl = SSL_new(ssl_context);

    if (ssl == NULL)
    {
        fprintf(stderr, "SSL creation failed.\n");
        close_server_socket(client_socket);

#ifdef _WIN32
        return 0;
#else
        return NULL;
#endif
    }

    if (SSL_set_fd(ssl, (int)client_socket) != 1)
    {
        fprintf(stderr, "SSL socket setup failed.\n");
        SSL_free(ssl);
        close_server_socket(client_socket);

#ifdef _WIN32
        return 0;
#else
        return NULL;
#endif
    }

    if (SSL_accept(ssl) <= 0)
    {
        fprintf(stderr, "TLS handshake failed.\n");
        ERR_print_errors_fp(stderr);
    }
    else
    {
        printf("Client connected securely using HTTPS.\n");

        handle_client(ssl);

        SSL_shutdown(ssl);
    }

    SSL_free(ssl);
    close_server_socket(client_socket);

#ifdef _WIN32
    return 0;
#else
    return NULL;
#endif
}