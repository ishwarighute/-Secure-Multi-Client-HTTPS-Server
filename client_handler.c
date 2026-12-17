#include <stdio.h>
#include <string.h>
#include <openssl/ssl.h>

#include "client_handler.h"
#include "config.h"

void handle_client(SSL *ssl)
{
    char buffer[BUFFER_SIZE];
    const char *response;
    int bytes_read;

    memset(buffer, 0, sizeof(buffer));

    bytes_read = SSL_read(ssl, buffer, sizeof(buffer) - 1);

    if (bytes_read <= 0)
    {
        printf("Failed to read client request.\n");
        return;
    }

    buffer[bytes_read] = '\0';

    printf("Client request: %s\n", buffer);

    if (strncmp(buffer, "GET / ", 6) == 0 ||
        strncmp(buffer, "GET /index.html ", 16) == 0)
    {
        response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n"
            "<!DOCTYPE html>"
            "<html><head><title>Secure Server</title></head>"
            "<body><h1>Welcome to Secure HTTPS Server</h1>"
            "<p>SSL/TLS connection successful.</p></body></html>";
    }
    else if (strncmp(buffer, "GET /about ", 11) == 0)
    {
        response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n"
            "<html><body><h1>About Us</h1>"
            "<p>Secure Multi-Client HTTPS Server.</p>"
            "</body></html>";
    }
    else
    {
        response =
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n"
            "\r\n"
            "<html><body><h1>404 - Page Not Found</h1>"
            "</body></html>";
    }

    if (SSL_write(ssl, response, (int)strlen(response)) <= 0)
    {
        printf("Failed to send HTTPS response.\n");
    }
    else
    {
        printf("HTTPS response sent successfully.\n");
    }
}