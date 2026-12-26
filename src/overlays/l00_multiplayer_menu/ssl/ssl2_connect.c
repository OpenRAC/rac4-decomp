/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

struct SSL;
typedef void (*CB)(void *, s32, s32);
typedef struct HandshakeBuffer BUF;
typedef struct {
    u8 pad0[0x4];
    s32 clear_text;
} Ssl2ConnectView4;
typedef struct {
    u8 pad0[0x4C];
    s32 sess_connect;
    u8 pad50[0x54 - 0x50];
    s32 sess_connect_good;
    u8 pad58[0x70 - 0x58];
    s32 sess_hit;
    u8 pad74[0x7C - 0x74];
    CB info_callback;
} CTX;
typedef struct SSL {
    s32 version;
    s32 type;
    u8 pad8[0x1C - 0x8];
    s32 in_handshake;
    void (*handshake_func)(void);
    s32 server;
    u8 pad28[0x2C - 0x28];
    s32 shutdown;
    s32 state;
    u8 pad34[0x3C - 0x34];
    BUF *init_buf;
    s32 init_num;
    u8 pad44[0x50 - 0x44];
    Ssl2ConnectView4 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xC0 - 0x60];
    CB info_callback;
    u8 padC4[0xDC - 0xC4];
    CTX *ctx;
} SSL;
struct SslConnection;
struct SSL2;
struct Ssl2SendMasterKeyView6;
extern void *crypto_random_get_method(void);
extern s32 crypto_random_reseed(void *, s32);
extern void err_clear_error(void);
extern s32 *libc_errno_ptr(void);
extern void *buf_mem_new(void);
extern void buf_mem_free(void *);
extern s32 buf_mem_grow(void *, s32);
extern void SSL_connect(void);
extern s32 ssl2_setup_buffers(void *);
extern s32 ssl2_client_hello(struct SSL2 *);
extern s32 ssl2_get_server_hello(struct SslConnection *);
extern s32 ssl2_send_master_key(struct Ssl2SendMasterKeyView6 *);
extern s32 ssl2_init_cipher_state(void *, s32);
extern s32 ssl2_client_finished(void *);
extern s32 ssl2_get_server_verify(void *);
extern s32 ssl2_get_server_finished(void *);
extern s32 ssl2_send_client_certificate(void *);
extern void ssl_update_cache(void *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Advance the SSLv2 client handshake on ssl. Return 1 on completion or the status
 * of the failed or pending step. */
s32 ssl2_connect(SSL *ssl) {
    BUF *buf;
    s32 ret = -1;
    CB cb = 0;
    s32 new_state, state;

    crypto_random_reseed(crypto_random_get_method(), 2);
    err_clear_error();
    *libc_errno_ptr() = 0;

    if (ssl->info_callback != 0) {
        cb = ssl->info_callback;
    } else {
        cb = ssl->ctx->info_callback;
    }

    ssl->in_handshake++;

    for (;;) {
        state = ssl->state;

        switch (ssl->state) {
        case 0x1000:
        case 0x1003:
        case 0x4000:
        case 0x5000:
            ssl->server = 0;
            if (cb != 0) {
                cb(ssl, 0x10, 1);
            }
            ssl->version = 2;
            ssl->type = 0x1000;
            buf = ssl->init_buf;
            if (buf == 0 && (buf = buf_mem_new()) == 0) {
                ret = -1;
                goto end;
            }
            if (!buf_mem_grow(buf, 0x800)) {
                ret = -1;
                goto end;
            }
            ssl->init_buf = buf;
            ssl->state = 0x1010;
            ssl->init_num = 0;
            ssl->ctx->sess_connect++;
            ssl->handshake_func = SSL_connect;
            if (!ssl2_setup_buffers(ssl)) {
                ret = -1;
                goto end;
            }
            break;

        case 0x1010:
        case 0x1011:
            ssl->shutdown = 0;
            ret = ssl2_client_hello((struct SSL2 *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1020;
            break;

        case 0x1020:
        case 0x1021:
            ret = ssl2_get_server_hello((struct SslConnection *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            if (!ssl->hit) {
                ssl->state = 0x1030;
                break;
            } else {
                ssl->state = 0x1080;
                break;
            }

        case 0x1030:
        case 0x1031:
            ret = ssl2_send_master_key((struct Ssl2SendMasterKeyView6 *)ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1080;
            break;

        /* Initialize the record ciphers before exchanging finished messages. */
        case 0x1080:
            if (!ssl2_init_cipher_state(ssl, 1)) {
                ret = -1;
                goto end;
            }
            ssl->s2->clear_text = 0;
            ssl->state = 0x1040;
            break;

        case 0x1040:
        case 0x1041:
            ret = ssl2_client_finished(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1060;
            break;

        case 0x1060:
        case 0x1061:
            ret = ssl2_get_server_verify(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1070;
            break;

        case 0x1070:
        case 0x1071:
            ret = ssl2_get_server_finished(ssl);
            if (ret <= 0) {
                goto end;
            }
            break;

        /* The server requested a client certificate. */
        case 0x1050:
        case 0x1051:
        case 0x1052:
        case 0x1053:
        case 0x1090:
            ret = ssl2_send_client_certificate(ssl);
            if (ret <= 0) {
                goto end;
            }
            ssl->init_num = 0;
            ssl->state = 0x1070;
            break;

        case 3:
            if (ssl->init_buf != 0) {
                buf_mem_free(ssl->init_buf);
                ssl->init_buf = 0;
            }
            ssl->init_num = 0;
            ssl_update_cache(ssl, 1);
            if (ssl->hit) {
                ssl->ctx->sess_hit++;
            }
            ret = 1;
            ssl->ctx->sess_connect_good++;
            if (cb != 0) {
                cb(ssl, 0x20, 1);
            }
            goto end;

        default:
            ERR_put_error(0x14, 0x7B, 0xFF, 0, 0);
            return -1;
        }

        if (cb != 0 && ssl->state != state) {
            new_state = ssl->state;
            ssl->state = state;
            cb(ssl, 0x1001, 1);
            ssl->state = new_state;
        }
    }
end:
    ssl->in_handshake--;
    if (cb != 0) {
        cb(ssl, 0x1002, ret);
    }
    return ret;
}
