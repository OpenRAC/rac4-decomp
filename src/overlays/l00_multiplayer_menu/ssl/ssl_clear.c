/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C36A8 */

typedef struct SslMethod SslMethod;

extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ssl_clear_bad_session(void *);
extern void ssl_session_free(void *);
extern void buf_mem_free(void *);
extern void ssl_clear_cipher_contexts(void *);
extern s32 SSL_accept(void *);
extern s32 ssl_switch_method(void *, SslMethod *);

struct SslMethod {
    s32 version;
    char pad04[0x8 - 0x4];
    void (*clear)(void *);
};

typedef struct SslContext {
    SslMethod *method;
    char pad04[0xA4 - 0x4];
    s32 fA4;
} SslContext;

typedef struct SslConnection {
    s32 version;
    s32 f04;
    SslMethod *method;
    char pad0C[0x18 - 0xC];
    s32 rwstate;
    char pad1C[0x20 - 0x1C];
    void *handshake_func;
    s32 server;
    char pad28[0x2C - 0x28];
    s32 f2C;
    s32 state;
    char pad34[0x38 - 0x34];
    s32 rstate;
    void *init_buf;
    char pad40[0x58 - 0x40];
    s32 f58;
    s32 hit;
    char pad60[0xB0 - 0x60];
    void *session;
    char padB4[0xD4 - 0xB4];
    s32 fD4;
    char padD8[0xDC - 0xD8];
    SslContext *ctx;
    char padE0[0x108 - 0xE0];
    s32 f108;
    s32 client_version;
} SslConnection;

/* Reset the connection state. Without the keep flag, a new connection gets the method of its context again. */
s32 SSL_clear(void *arg0, s32 keep) {
    SslConnection *s = (SslConnection *)arg0;

    if (s->method == 0) {
        ERR_put_error(0x14, 0xA5, 0xBC, 0, 0);
        return 0;
    }
    if (ssl_clear_bad_session(s)) {
        ssl_session_free(s->session);
        s->session = 0;
    }
    s->fD4 = 0;
    s->hit = 0;
    s->state = s->server ? 0x6000 : 0x5000;
    s->f2C = 0;
    s->f04 = 0;
    s->version = s->method->version;
    s->client_version = s->version;
    s->rwstate = 1;
    s->rstate = 0xF0;
    s->f58 = s->ctx->fA4;
    if (s->init_buf != 0) {
        buf_mem_free(s->init_buf);
        s->init_buf = 0;
    }
    ssl_clear_cipher_contexts(s);
    s->f108 = 0;
    if (!keep && (s->session == 0 || s->handshake_func == (void *)SSL_accept)) {
        if (!ssl_switch_method(s, s->ctx->method)) {
            return 0;
        }
    } else {
        s->method->clear(s);
    }
    return 1;
}
