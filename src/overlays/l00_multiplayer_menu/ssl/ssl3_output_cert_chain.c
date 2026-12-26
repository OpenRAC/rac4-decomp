/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004EB100). */
/* log: v1 ssl3_output_cert_chain shape */
typedef struct {
    s32 num;
    void **data;
} CertificateStack;

typedef struct {
    s32 length;
    u8 *data;
} MessageBuffer;

typedef struct {
    u8 _p0[0x18];
    void *cert_store;
    u8 _p1C[0x110 - 0x1C];
    CertificateStack *extra_certs;
} SslContext;

typedef struct {
    u8 _p0[0x3C];
    MessageBuffer *init_buf;
    u8 _p40[0x88 - 0x40];
    CertificateStack *chain;
    u8 _p8C[0xDC - 0x8C];
    SslContext *ctx;
} SslConnection;

typedef struct {
    s32 type;
    void *x509;
} X509Object;

extern s32 buf_mem_grow(void *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *ssl_dispatch_store_ctx_new(void);
extern s32 ssl_dispatch_store_ctx_init(void *, void *, void *, void *);
extern void *ssl_dispatch_issuer(void *);
extern s32 ssl_dispatch_find_subject(void *, s32, void *, X509Object *);
extern void ssl_dispatch_cert_free(void *);
extern s32 ssl_dispatch_cert_encode(void *, u8 **);
extern void *ssl_dispatch_subject(void *);
extern s32 ssl_dispatch_name_compare(void *, void *);
extern void ssl_dispatch_store_ctx_cleanup(void *);
extern void ssl_dispatch_store_ctx_free(void *);

/* Builds the Certificate handshake message from the certificate and its chain (or the configured
   extra certificates). Returns the message length, or 0 on failure. */
unsigned long ssl3_output_cert_chain(SslConnection *ssl, void *cert) {
    u8 *p;
    s32 cert_len, i;
    unsigned long total = 7;
    MessageBuffer *buf;
    void *store_ctx = 0;
    X509Object obj;

    buf = ssl->init_buf;
    if (!buf_mem_grow(buf, 0x800)) {
        ERR_put_error(20, 148, 0x807, 0, 0);
        return 0;
    }
    if (cert != 0) {
        if (ssl->ctx->cert_store != 0) {
            store_ctx = ssl_dispatch_store_ctx_new();
            if (store_ctx == 0) {
                return 0;
            }
            ssl_dispatch_store_ctx_init(store_ctx, ssl->ctx->cert_store, 0, 0);
        }
        for (;;) {
            cert_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(cert_len + total + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[total];
            p[0] = (u8)((cert_len >> 16) & 0xff), p[1] = (u8)((cert_len >> 8) & 0xff), p[2] = (u8)(cert_len & 0xff), p += 3;
            ssl_dispatch_cert_encode(cert, &p);
            total += cert_len + 3;
            if (ssl_dispatch_name_compare(ssl_dispatch_subject(cert), ssl_dispatch_issuer(cert)) == 0) {
                break;
            }
            if (ssl->ctx->cert_store == 0 || ssl->chain != 0) {
                break;
            }
            i = ssl_dispatch_find_subject(store_ctx, 1, ssl_dispatch_issuer(cert), &obj);
            if (i <= 0) {
                break;
            }
            cert = obj.x509;
            ssl_dispatch_cert_free(cert);
        }
        if (ssl->ctx->cert_store != 0) {
            ssl_dispatch_store_ctx_cleanup(store_ctx);
            ssl_dispatch_store_ctx_free(store_ctx);
        }
    }

    if (ssl->chain != 0) {
        for (i = 0; i < ssl->chain->num; i++) {
            cert = ssl->chain->data[i];
            cert_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(cert_len + total + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[total];
            p[0] = (u8)((cert_len >> 16) & 0xff), p[1] = (u8)((cert_len >> 8) & 0xff), p[2] = (u8)(cert_len & 0xff), p += 3;
            ssl_dispatch_cert_encode(cert, &p);
            total += cert_len + 3;
        }
    }

    if (ssl->ctx->extra_certs != 0) {
        for (i = 0; i < ssl->ctx->extra_certs->num; i++) {
            cert = ssl->ctx->extra_certs->data[i];
            cert_len = ssl_dispatch_cert_encode(cert, 0);
            if (!buf_mem_grow(buf, (s32)(cert_len + total + 3))) {
                ERR_put_error(20, 148, 0x807, 0, 0);
                return 0;
            }
            p = &buf->data[total];
            p[0] = (u8)((cert_len >> 16) & 0xff), p[1] = (u8)((cert_len >> 8) & 0xff), p[2] = (u8)(cert_len & 0xff), p += 3;
            ssl_dispatch_cert_encode(cert, &p);
            total += cert_len + 3;
        }
    }

    total -= 7;
    p = &buf->data[4];
    p[0] = (u8)((total >> 16) & 0xff), p[1] = (u8)((total >> 8) & 0xff), p[2] = (u8)(total & 0xff), p += 3;
    total += 3;
    p = &buf->data[0];
    *(p++) = 0xB;
    p[0] = (u8)((total >> 16) & 0xff), p[1] = (u8)((total >> 8) & 0xff), p[2] = (u8)(total & 0xff), p += 3;
    total += 4;
    return total;
}
