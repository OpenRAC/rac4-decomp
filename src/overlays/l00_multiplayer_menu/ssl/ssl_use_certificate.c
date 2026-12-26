/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C4F48). */
extern void *ssl_cert_new(void);
extern void ssl_cert_free(void *);
extern s32 ssl_set_cert(void *, void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct S_004C4F48B { s32 pad[0x28]; void *cert; } S_004C4F48B;
typedef struct Type2 {
    s32 pad0[0x21];
    void *cert;
    s32 pad1[0x15];
    S_004C4F48B *ctx;
} Type2;

/* Installs a certificate on the connection, first giving it its own certificate container if it
   shares the context's. Returns 1 on success. */
s32 ssl_use_certificate(Type2 *ssl, void *x509) {
    void *cert;
    if (x509 == 0) {
        ERR_put_error(0x14, 0xC7, 0x23, 0, 0);
        return 0;
    }
    if (ssl->cert == 0 || ssl->cert == ssl->ctx->cert) {
        cert = ssl_cert_new();
        if (cert == 0) {
            ERR_put_error(0x14, 0xC7, 0x21, 0, 0);
            return 0;
        }
        if (ssl->cert != 0) {
            ssl_cert_free(ssl->cert);
        }
        ssl->cert = cert;
        return ssl_set_cert(cert, x509);
    }
    return ssl_set_cert(ssl->cert, x509);
}
