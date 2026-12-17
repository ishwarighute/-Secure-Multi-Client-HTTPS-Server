#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include <openssl/ssl.h>

/* Handle an HTTPS client connection */
void handle_client(SSL *ssl);

#endif