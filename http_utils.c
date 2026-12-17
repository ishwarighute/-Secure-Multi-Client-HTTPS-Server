#include <stdio.h>
#include <string.h>
#include "http_utils.h"

int send_http_response(
    SSL *ssl,
    int status_code,
    const char *status_text,
    const char *content_type,
    const char *body)
{
    char header[1024];

    int body_length = (int)strlen(body);

    int header_length = snprintf(
        header,
        sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: close\r\n"
        "\r\n",
        status_code,
        status_text,
        content_type,
        body_length
    );

    if (header_length < 0 || header_length >= (int)sizeof(header))
        return 0;

    if (SSL_write(ssl, header, header_length) <= 0)
        return 0;

    if (body_length > 0 &&
        SSL_write(ssl, body, body_length) <= 0)
        return 0;

    return 1;
}

int get_mime_type(const char *filename)
{
    const char *extension = strrchr(filename, '.');

    if (extension == NULL)
        return 0;

    if (strcmp(extension, ".html") == 0)
        return 1;

    if (strcmp(extension, ".css") == 0)
        return 2;

    if (strcmp(extension, ".js") == 0)
        return 3;

    if (strcmp(extension, ".png") == 0)
        return 4;

    if (strcmp(extension, ".jpg") == 0 ||
        strcmp(extension, ".jpeg") == 0)
        return 5;

    return 0;
}