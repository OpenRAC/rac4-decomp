/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* OpenSSL ssl2_connect (s2_clnt.c) */
typedef void (*Callback)(void *, s32, s32);
typedef struct Ctx {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x54 - 0x50];
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    Callback info_callback;
} Ctx;
typedef struct State2 {
    s32 pad0;
    s32 clear_text;
} State2;
typedef struct Type1 {
    s32 version;
    s32 type;
    u8 pad8[0x1C - 8];
    s32 in_handshake;
    s32 (*handshake_func)(void *);
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    void *init_buf;
    s32 init_num;
    u8 pad44[0x50 - 0x44];
    State2 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xC0 - 0x60];
    Callback info_callback;
    u8 padC4[0xDC - 0xC4];
    Ctx *ctx;
} Type1;

extern void *crypto_random_get_method(void);
extern s32 crypto_random_reseed(void *, s32);
extern void err_clear_error(void);
extern s32 *libc_errno_ptr(void);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void *buf_mem_new(void);
extern s32 buf_mem_grow(void *, s32);
extern void buf_mem_free(void *);
extern s32 SSL_connect(void *);
extern s32 ssl2_setup_buffers(Type1 *);
extern s32 ssl2_client_hello(Type1 *);
extern s32 ssl2_get_server_hello(Type1 *);
extern s32 ssl2_send_master_key(Type1 *);
extern s32 ssl2_client_finished(Type1 *);
extern s32 ssl2_send_client_certificate(Type1 *);
extern s32 ssl2_get_server_verify(Type1 *);
extern s32 ssl2_get_server_finished(Type1 *);
extern s32 ssl2_init_cipher_state(Type1 *, s32);
extern void ssl_update_cache(Type1 *, s32);

/* Steps the connect state machine until it finishes or a step blocks, reporting state changes to the info callback. */
s32 ssl2_connect(Type1 *s) {
    void *buf;
    Callback cb;
    s32 ret;
    s32 new_state, state;

    crypto_random_reseed(crypto_random_get_method(), 2);
    err_clear_error();
    *libc_errno_ptr() = 0;
    if (s->info_callback != NULL) {
        cb = s->info_callback;
    } else {
        cb = s->ctx->info_callback;
    }
    s->in_handshake++;
    for (;;) {
        state = s->state;
        switch (s->state) {
        case 0x4000:
        case 0x1000:
        case 0x1003:
        case 0x5000:
            s->server = 0;
            if (cb != NULL) {
                cb(s, 0x10, 1);
            }
            s->version = 2;
            s->type = 0x1000;
            buf = s->init_buf;
            if (buf == NULL && (buf = buf_mem_new()) == NULL) {
                ret = -1;
                goto end;
            }
            if (!buf_mem_grow(buf, 0x800)) {
                ret = -1;
                goto end;
            }
            s->init_buf = buf;
            s->init_num = 0;
            s->state = 0x1010;
            s->ctx->sess_connect++;
            s->handshake_func = SSL_connect;
            if (!ssl2_setup_buffers(s)) {
                ret = -1;
                goto end;
            }
            break;
        case 0x1010:
        case 0x1011:
            s->shutdown = 0;
            ret = ssl2_client_hello(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1020;
            break;
        case 0x1020:
        case 0x1021:
            ret = ssl2_get_server_hello(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            if (!s->hit) {
                s->state = 0x1030;
            } else {
                s->state = 0x1080;
            }
            break;
        case 0x1030:
        case 0x1031:
            ret = ssl2_send_master_key(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1080;
            break;
        case 0x1080:
            if (!ssl2_init_cipher_state(s, 1)) {
                ret = -1;
                goto end;
            }
            s->s2->clear_text = 0;
            s->state = 0x1040;
            break;
        case 0x1040:
        case 0x1041:
            ret = ssl2_client_finished(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1060;
            break;
        case 0x1060:
        case 0x1061:
            ret = ssl2_get_server_verify(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1070;
            break;
        case 0x1070:
        case 0x1071:
            ret = ssl2_get_server_finished(s);
            if (ret <= 0) {
                goto end;
            }
            break;
        case 0x1050:
        case 0x1051:
        case 0x1052:
        case 0x1053:
        case 0x1090:
            ret = ssl2_send_client_certificate(s);
            if (ret <= 0) {
                goto end;
            }
            s->init_num = 0;
            s->state = 0x1070;
            break;
        case 3:
            if (s->init_buf != NULL) {
                buf_mem_free(s->init_buf);
                s->init_buf = NULL;
            }
            s->init_num = 0;
            ssl_update_cache(s, 1);
            if (s->hit) {
                s->ctx->sess_hit++;
            }
            ret = 1;
            s->ctx->sess_connect_good++;
            if (cb != NULL) {
                cb(s, 0x20, 1);
            }
            goto end;
        default:
            ERR_put_error(0x14, 0x7B, 0xFF, 0, 0);
            return -1;
        }
        if (cb != NULL && s->state != state) {
            new_state = s->state;
            s->state = state;
            cb(s, 0x1001, 1);
            s->state = new_state;
        }
    }
end:
    s->in_handshake--;
    if (cb != NULL) {
        cb(s, 0x1002, ret);
    }
    return ret;
}
