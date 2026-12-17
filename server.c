#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <winsock2.h>
#include <ws2tcpip.h>

#include <openssl/ssl.h>
#include <openssl/err.h>

#define PORT 8080
#define BUFFER_SIZE 8192
#define MAX_CLIENTS FD_SETSIZE

#define CERT_FILE "certs/server.crt"
#define KEY_FILE  "certs/server.key"

SSL_CTX *create_ssl_context()
{
    SSL_CTX *ctx;

    ctx = SSL_CTX_new(TLS_server_method());

    if (ctx == NULL)
    {
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_certificate_file(
            ctx, CERT_FILE, SSL_FILETYPE_PEM) <= 0)
    {
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_PrivateKey_file(
            ctx, KEY_FILE, SSL_FILETYPE_PEM) <= 0)
    {
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        exit(EXIT_FAILURE);
    }

    if (!SSL_CTX_check_private_key(ctx))
    {
        fprintf(stderr, "Private key verification failed!\n");
        SSL_CTX_free(ctx);
        exit(EXIT_FAILURE);
    }

    printf("SSL Context initialized successfully!\n");

    return ctx;
}

void send_response(SSL *ssl, const char *status,
                   const char *content_type, const char *body)
{
    char response[BUFFER_SIZE];

    int body_length = (int)strlen(body);

    snprintf(response, sizeof(response),
             "HTTP/1.1 %s\r\n"
             "Content-Type: %s\r\n"
             "Content-Length: %d\r\n"
             "Connection: close\r\n"
             "\r\n"
             "%s",
             status, content_type, body_length, body);

    SSL_write(ssl, response, (int)strlen(response));
}

void handle_client(SSL *ssl)
{
    char buffer[BUFFER_SIZE];

    memset(buffer, 0, sizeof(buffer));

    int bytes = SSL_read(ssl, buffer, sizeof(buffer) - 1);

    if (bytes <= 0)
    {
        SSL_shutdown(ssl);
        SSL_free(ssl);
        return;
    }

    printf("\nHTTPS Request:\n%s\n", buffer);

    if (strncmp(buffer, "GET / ", 6) == 0)
    {
        const char *page =
            "<html><head><title>Secure Server</title></head>"
            "<body><h1>Welcome to Secure HTTPS Server</h1>"
            "<p>SSL/TLS connection successful.</p></body></html>";

        send_response(ssl, "200 OK", "text/html", page);
    }
    else if (strncmp(buffer, "GET /about", 10) == 0)
    {
        const char *page =
            "<html><body><h1>About HTTPS Server</h1>"
            "<p>Multi-client secure web server.</p>"
            "</body></html>";

        send_response(ssl, "200 OK", "text/html", page);
    }
    else
    {
        const char *page =
            "<html><body><h1>404 Not Found</h1></body></html>";

        send_response(ssl, "404 Not Found", "text/html", page);
    }

    SSL_shutdown(ssl);
    SSL_free(ssl);
}

int main()
{
    WSADATA wsaData;

    SOCKET server_socket, client_socket;

    struct sockaddr_in server_address, client_address;

    int client_length = sizeof(client_address);

    fd_set read_fds;

    SSL_CTX *ssl_ctx;

    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        printf("Winsock initialization failed!\n");
        return 1;
    }

    SSL_library_init();
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();

    ssl_ctx = create_ssl_context();

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == INVALID_SOCKET)
    {
        printf("Socket creation failed!\n");
        SSL_CTX_free(ssl_ctx);
        WSACleanup();
        return 1;
    }

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket,
             (struct sockaddr *)&server_address,
             sizeof(server_address)) == SOCKET_ERROR)
    {
        printf("Bind failed! Error: %d\n", WSAGetLastError());
        closesocket(server_socket);
        SSL_CTX_free(ssl_ctx);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, SOMAXCONN) == SOCKET_ERROR)
    {
        printf("Listen failed!\n");
        closesocket(server_socket);
        SSL_CTX_free(ssl_ctx);
        WSACleanup();
        return 1;
    }

    printf("\n====================================\n");
    printf(" Secure Multi-Client HTTPS Server\n");
    printf("====================================\n");
    printf("Server running on port %d\n", PORT);
    printf("Open https://localhost:8080\n");

    while (1)
    {
        FD_ZERO(&read_fds);
        FD_SET(server_socket, &read_fds);

        int activity = select(0, &read_fds, NULL, NULL, NULL);

        if (activity == SOCKET_ERROR)
        {
            printf("Select failed!\n");
            break;
        }

        if (FD_ISSET(server_socket, &read_fds))
        {
            client_socket = accept(
                server_socket,
                (struct sockaddr *)&client_address,
                &client_length);

            if (client_socket != INVALID_SOCKET)
            {
                SSL *ssl = SSL_new(ssl_ctx);

                if (ssl == NULL)
                {
                    closesocket(client_socket);
                    continue;
                }

                SSL_set_fd(ssl, (int)client_socket);

                if (SSL_accept(ssl) <= 0)
                {
                    ERR_print_errors_fp(stderr);
                    SSL_free(ssl);
                    closesocket(client_socket);
                    continue;
                }

                printf("\nSecure client connected!\n");

                handle_client(ssl);

                closesocket(client_socket);
            }
        }
    }

    closesocket(server_socket);

    SSL_CTX_free(ssl_ctx);

    EVP_cleanup();
    WSACleanup();

    return 0;
}