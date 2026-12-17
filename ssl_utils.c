#include <stdio.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#include "ssl_utils.h"
#include "config.h"

void initialize_openssl(void)
{
    if (OPENSSL_init_ssl(0, NULL) != 1)
    {
        fprintf(stderr, "OpenSSL initialization failed.\n");
        ERR_print_errors_fp(stderr);
    }
}

SSL_CTX *create_ssl_context(void)
{
    SSL_CTX *ctx;

    ctx = SSL_CTX_new(TLS_server_method());

    if (ctx == NULL)
    {
        fprintf(stderr, "Unable to create SSL context.\n");
        ERR_print_errors_fp(stderr);
        return NULL;
    }

    SSL_CTX_set_min_proto_version(ctx, TLS1_2_VERSION);

    if (SSL_CTX_use_certificate_file(ctx, CERT_FILE, SSL_FILETYPE_PEM) <= 0)
    {
        fprintf(stderr, "Unable to load SSL certificate.\n");
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        return NULL;
    }

    if (SSL_CTX_use_PrivateKey_file(ctx, KEY_FILE, SSL_FILETYPE_PEM) <= 0)
    {
        fprintf(stderr, "Unable to load private key.\n");
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        return NULL;
    }

    if (!SSL_CTX_check_private_key(ctx))
    {
        fprintf(stderr, "Certificate and private key do not match.\n");
        ERR_print_errors_fp(stderr);
        SSL_CTX_free(ctx);
        return NULL;
    }

    printf("SSL context created successfully.\n");

    return ctx;
}

void cleanup_openssl(void)
{
    OPENSSL_cleanup();
}