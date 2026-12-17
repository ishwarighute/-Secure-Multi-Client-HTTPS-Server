#ifndef HTTP_UTILS_H
#define HTTP_UTILS_H

#include <openssl/ssl.h>

int send_http_response(
    SSL *ssl,
    int status_code,
    const char *status_text,
    const char *content_type,
    const char *body
);

int get_mime_type(const char *filename);

#endif