/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C0EC8). */
typedef struct Type2 {
    s32 length;
    u8 *data;
} Type2;
typedef struct Ssl2State {
    u8 _00[0x90];
    s32 conn_id_length;
    u8 conn_id[16];
} Ssl2State;
typedef struct Ssl2Connection {
    u8 _00[0x30];
    s32 state;
    u8 _34[0x3C - 0x34];
    Type2 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 _48[0x50 - 0x48];
    Ssl2State *s2;
} Ssl2Connection;
typedef struct Type5 {
    u8 pad0[0x6C];
    s32 len;
    u8 data[1];
} Type5;
typedef struct Type6 {
    s32 pad0;
    u8 *buf;
} Type6;
typedef struct Type7 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type6 *b;
    s32 pos;
    u8 pad44[0x50 - 0x44];
    Type5 *p;
} Type7;

typedef struct CertKeyPair {
    void *x509;
    void *private_key;
} CertKeyPair;
typedef struct Type9 {
    s32 pad0;
    u8 *key;
} Type9;
typedef struct Type10 {
    u8 pad0[0x90];
    Type9 *sess_cert;
} Type10;
typedef struct Type11 {
    u8 pad0[0xA4];
    s32 key_len;
    u8 key[1];
} Type11;
typedef struct SslContext {
    u8 pad0[0x80];
    void (*cb)(void *, s32, s32, void *);
    void *arg;
    u8 pad88[0xDC - 0x88];
    s32 (*client_cert_cb)(void *, void **, void **);
    u8 pade0[0x100 - 0xE0];
    void *md;
} SslContext;
typedef struct Type13 {
    s32 pad0;
    u8 *data;
} Type13;
typedef struct SslConnection {
    u8 pad0[0x18];
    s32 rwstate;
    u8 pad1C[0x30 - 0x1C];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type13 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type11 *s2;
    u8 pad54[0x84 - 0x54];
    Type9 *cert;
    u8 pad88[0xB0 - 0x88];
    Type10 *session;
    u8 padB4[0xC4 - 0xB4];
    void (*msg_cb)(void *, s32, s32, void *);
    void *msg_arg;
    u8 padCC[0xDC - 0xCC];
    SslContext *ctx;
    u8 padE0[0x128 - 0xE0];
    void *sign_ctx;
} SslConnection;

struct Type7;
extern s32 ssl2_read(struct Type7 *, u8 *, s32);
extern s32 ssl2_partial_read(struct Type7 *, s32, s32);
extern void ssl2_send_error(struct Type7 *, s32);
extern s32 ssl_use_certificate(SslConnection *, void *);
extern s32 ssl_use_private_key(SslConnection *, void *);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_key_free(void *);
extern s32 evp_digest_init(void *, void *);
extern void evp_digest_update(void *, void *, s32);
extern s32 ssl_dispatch_cert_encode(void *, u8 **);
extern s32 evp_sign_final(void *, u8 *, u32 *, void *);

/* Answers a certificate request: reads it, asks the callback for a certificate and key, and
   sends either a no-certificate error or a signed certificate message. Returns the write result
   or -1. */
s32 ssl2_send_client_certificate(SslConnection *ssl) {
    u8 *buf = ssl->init_buf->data;
    u8 *challenge = buf + 2;
    s32 challenge_length = 0;
    s32 i;
    s32 no_cert = 0;
    void (*info_callback)(void *, s32, s32, void *) = 0;
    void *info_arg = 0;
    u8 *p;
    u8 *body;
    u32 n;
    void *certificate;
    void *private_key;

    if (ssl->state == 0x1050) {
        i = ssl2_read((struct Type7 *)ssl, buf + ssl->init_num, 0x21 - ssl->init_num);
        if (i < 0x11 - ssl->init_num) {
            return ssl2_partial_read((struct Type7 *)ssl, 0x64, i);
        }
        if (buf[1] != 1) {
            ssl2_send_error((struct Type7 *)ssl, 6);
            ERR_put_error(0x14, 0x64, 0x66, 0, 0);
            return -1;
        }
        challenge_length = i - 1;
        if (ssl->cert == 0 || ((CertKeyPair *)ssl->cert->key)->x509 == 0 || ((CertKeyPair *)ssl->cert->key)->private_key == 0) {
            ssl->state = 0x1090;
        } else {
            ssl->state = 0x1052;
        }
    }

    if (ssl->state == 0x1090) {
        i = 0;
        certificate = 0;
        private_key = 0;
        if (ssl->ctx->client_cert_cb != 0) {
            i = ssl->ctx->client_cert_cb(ssl, &certificate, &private_key);
        }
        if (i < 0) {
            ssl->rwstate = 4;
            return -1;
        }
        ssl->rwstate = 1;
        if (i == 1 && private_key != 0 && certificate != 0) {
            ssl->state = 0x1052;
            if (!ssl_use_certificate(ssl, certificate) || !ssl_use_private_key(ssl, private_key)) {
                i = 0;
            }
            ssl_dispatch_cert_free(certificate);
            ssl_dispatch_key_free(private_key);
        } else if (i == 1) {
            if (certificate != 0) {
                ssl_dispatch_cert_free(certificate);
            }
            if (private_key != 0) {
                ssl_dispatch_key_free(private_key);
            }
            ERR_put_error(0x14, 0x64, 0x6A, 0, 0);
            i = 0;
        }
        if (i == 0) {
            p = buf;
            ssl->state = 0x1051;
            *(p++) = 0;
            p[0] = 0;
            p[1] = 2;
            p += 2;
            ssl->init_num = 3;
            ssl->init_off = 0;
            no_cert = 1;
        }
    }

    if (ssl->state == 0x1051) {
        i = ssl2_do_write((Ssl2Connection *)ssl);
        if (no_cert == 1) {
            if (ssl->msg_cb != 0) {
                info_callback = ssl->msg_cb;
                info_arg = ssl->msg_arg;
            } else if (ssl->ctx->cb != 0) {
                info_callback = ssl->ctx->cb;
                info_arg = ssl->ctx->arg;
            }
            if (info_callback != 0) {
                info_callback(ssl, 0x4008, 2, info_arg);
            }
        }
        return i;
    }

    if (ssl->state == 0x1052) {
        if (evp_digest_init(ssl->sign_ctx, ssl->ctx->md) == 0) {
            return -1;
        }
        evp_digest_update(ssl->sign_ctx, ssl->s2->key, ssl->s2->key_len);
        evp_digest_update(ssl->sign_ctx, challenge, challenge_length);
        p = buf;
        n = ssl_dispatch_cert_encode(((CertKeyPair *)ssl->session->sess_cert->key)->x509, &p);
        evp_digest_update(ssl->sign_ctx, buf, n);
        p = buf;
        body = p + 6;
        *(p++) = 8;
        *(p++) = 1;
        n = ssl_dispatch_cert_encode(((CertKeyPair *)ssl->cert->key)->x509, &body);
        p[0] = (n >> 8) & 0xff;
        p[1] = n & 0xff;
        p += 2;
        if (evp_sign_final(ssl->sign_ctx, body, &n, ((CertKeyPair *)ssl->cert->key)->private_key) <= 0) {
            goto fail;
        }
        p[0] = (n >> 8) & 0xff;
        p[1] = n & 0xff;
        p += 2;
        body += n;
        ssl->init_num = body - buf;
        ssl->init_off = 0;
        ssl->state = 0x1053;
    }
    return ssl2_do_write((Ssl2Connection *)ssl);
fail:
    return -1;
}
