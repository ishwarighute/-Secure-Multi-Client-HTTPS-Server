#ifndef SSL_UTILS_H
#define SSL_UTILS_H

#include <openssl/ssl.h>
#include <openssl/err.h>

/* Initialize OpenSSL */
void initialize_openssl(void);

/* Create SSL server context */
SSL_CTX *create_ssl_context(void);

/* Clean up OpenSSL */
void cleanup_openssl(void);

#endif