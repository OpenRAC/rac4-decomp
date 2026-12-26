/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Stack {
    s32 num;
    s32 *data;
} Stack;
typedef struct Buf {
    s32 length;
    u8 *data;
} Buf;
typedef struct CertPkey {
    void *certificate;
} CertPkey;
typedef struct Cert {
    s32 pad0;
    CertPkey *key;
} Cert;
typedef struct Session {
    u8 pad0[0x44];
    s32 session_id_length;
    u8 pad48[0x90 - 0x48];
    Cert *cert;
    void *peer;
    u8 pad98[0xAC - 0x98];
    s32 cipher;
    u8 padB0[0xB8 - 0xB0];
    void *ciphers;
} Session;
typedef struct State2 {
    u8 pad0[0x90];
    s32 conn_id_length;
    u8 conn_id[0xE8 - 0x94];
    s32 tmp_conn_id_length;
    s32 tmp_cert_type;
    s32 tmp_cert_length;
    s32 tmp_csl;
} State2;
typedef void (*Callback)(void *, s32, s32, s32);
typedef struct Ctx {
    u8 pad0[0x80];
    Callback cb;
    s32 arg;
} Ctx;
typedef struct Type1 {
    s32 version;
    u8 pad4[0x30 - 4];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Buf *init_buf;
    s32 init_num;
    u8 pad44[0x50 - 0x44];
    State2 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    Session *session;
    u8 padB4[0xC4 - 0xB4];
    Callback cb;
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    Ctx *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
} Type1;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl2_read(Type1 *, u8 *, s32);
extern s32 ssl2_partial_read(Type1 *, s64, s32);
extern void ssl2_send_error_ntsc(Type1 *, s32);
extern s32 buf_mem_grow(Buf *, s32);
extern s32 ssl_get_new_session(Type1 *, s32);
extern s32 ssl2_verify_server_certificate(Type1 *, s32, s32, u8 *);
extern void *ssl_decode_cipher_list_ntsc(Type1 *, u8 *, s32, void **);
extern void sk_compare_func_install(void *, s32);
extern s32 ssl_cipher_ptr_compare(const void *, const void *);
extern s32 ssl_get_sorted_ciphers(Type1 *);
extern s32 sk_find(void *, s32);
extern void ssl_dispatch_cert_free(void *);
extern void ssl_dispatch_cert_retain(void *);
extern void libc_memcpy(void *, void *, s32);

/* Read the 11-byte server hello header, then the certificate, cipher list and connection id it announces. */
s32 ssl2_get_server_hello(Type1 *s) {
    u8 *buf, *p;
    s32 i, j;
    u32 n;
    Callback cb = NULL;
    s32 arg = 0;
    void *sk;
    Stack *cl;

    if (s->cb != NULL) {
        cb = s->cb;
        arg = s->arg;
    } else if (s->ctx->cb != NULL) {
        cb = s->ctx->cb;
        arg = s->ctx->arg;
    }
    p = s->init_buf->data;
    if (s->state == 0x1020) {
        i = ssl2_read(s, p + s->init_num, 11 - s->init_num);
        if (i < 11 - s->init_num) {
            return ssl2_partial_read(s, 0x6D, i);
        }
        if (*(p++) != 4) {
            if (p[-1] != 0) {
                ssl2_send_error_ntsc(s, 0);
                ERR_put_error(0x14, 0x6D, 0xD4, 0, 0);
            } else {
                ERR_put_error(0x14, 0x6D, 0xC8, 0, 0);
            }
            return -1;
        }
        s->hit = *(p++) ? 1 : 0;
        s->s2->tmp_cert_type = *(p++);
        i = (p[0] << 8) | p[1];
        p += 2;
        if (i < s->version) {
            s->version = i;
        }
        n = (p[0] << 8) | p[1];
        p += 2;
        s->s2->tmp_cert_length = n;
        n = (p[0] << 8) | p[1];
        p += 2;
        s->s2->tmp_csl = n;
        n = (p[0] << 8) | p[1];
        p += 2;
        if (n > 16) {
            ERR_put_error(0x14, 0x6D, 0x456, 0, 0);
            return -1;
        }
        s->s2->tmp_conn_id_length = n;
        s->state = 0x1021;
        s->init_num = 0;
    }
    j = s->s2->tmp_cert_length + s->s2->tmp_csl + s->s2->tmp_conn_id_length - s->init_num;
    if (!buf_mem_grow(s->init_buf, j + s->init_num)) {
        return -1;
    }
    buf = s->init_buf->data;
    i = ssl2_read(s, buf + s->init_num, j);
    if (i != j) {
        return ssl2_partial_read(s, 0x6D, i);
    }
    p = buf;
    if (s->hit) {
        if (s->s2->tmp_cert_length != 0) {
            if (cb != NULL) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x6D, 0xD8, 0, 0);
            return -1;
        }
        if (s->s2->tmp_cert_type != 0 && !(s->options & 0x10)) {
            if (cb != NULL) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x6D, 0xD9, 0, 0);
            return -1;
        }
        if (s->s2->tmp_csl != 0) {
            if (cb != NULL) {
                cb(s, 0x4004, 0, arg);
            }
            ERR_put_error(0x14, 0x6D, 0xDA, 0, 0);
            return -1;
        }
    } else {
        if (s->session->session_id_length != 0) {
            if (!ssl_get_new_session(s, 0)) {
                ssl2_send_error_ntsc(s, 0);
                return -1;
            }
        }
        if (ssl2_verify_server_certificate(s, s->s2->tmp_cert_type, s->s2->tmp_cert_length, buf) <= 0) {
            ssl2_send_error_ntsc(s, 4);
            return -1;
        }
        p = buf + s->s2->tmp_cert_length;
        if (s->s2->tmp_csl == 0) {
            ssl2_send_error_ntsc(s, 1);
            ERR_put_error(0x14, 0x6D, 0xB8, 0, 0);
            return -1;
        }
        sk = ssl_decode_cipher_list_ntsc(s, p, s->s2->tmp_csl, &s->session->ciphers);
        p += s->s2->tmp_csl;
        if (sk == NULL) {
            ssl2_send_error_ntsc(s, 0);
            ERR_put_error(0x14, 0x6D, 0x21, 0, 0);
            return -1;
        }
        sk_compare_func_install(sk, (s32)ssl_cipher_ptr_compare);
        cl = (Stack *)ssl_get_sorted_ciphers(s);
        for (i = 0; i < cl->num; i++) {
            if (sk_find(sk, cl->data[i]) >= 0) {
                break;
            }
        }
        if (i >= cl->num) {
            ssl2_send_error_ntsc(s, 1);
            ERR_put_error(0x14, 0x6D, 0xB9, 0, 0);
            return -1;
        }
        s->session->cipher = cl->data[i];
        if (s->session->peer != NULL) {
            ssl_dispatch_cert_free(s->session->peer);
        }
        ssl_dispatch_cert_retain(s->session->cert->key->certificate);
        s->session->peer = s->session->cert->key->certificate;
    }
    s->s2->conn_id_length = s->s2->tmp_conn_id_length;
    libc_memcpy(s->s2->conn_id, p, s->s2->tmp_conn_id_length);
    return 1;
}
