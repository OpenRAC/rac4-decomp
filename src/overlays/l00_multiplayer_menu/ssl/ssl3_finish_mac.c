/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004C9E08 */

typedef struct {
    u8 pad0[8];
    s32 (*setup_key_block)(void *);
    u8 padC[4];
    s32 (*change_cipher_state)(void *, s32);
    s32 (*final_finish_mac)(void *, s32, s32, u8 *, s32, u8 *);
    u8 pad18[8];
    u8 client_finished_label[0x14];
    s32 client_label_length;
    u8 server_finished_label[0x14];
    s32 server_label_length;
} SslEncMethods;

typedef struct {
    u8 pad0[0x54];
    SslEncMethods *enc_methods;
} SslMethod;

typedef struct {
    unsigned long flags;
    u8 pad8[0xF0];
    s32 md5_digest;
    s32 sha1_digest;
    u8 pad100[0x28];
    u8 finish_mac[4];
    u8 pad12C[0x30];
    s32 new_cipher;
    u8 pad160[0x28];
    s32 key_block;
} Ssl3State;

typedef struct {
    u8 pad0[0xAC];
    s32 cipher;
} SslSession;

typedef struct {
    u8 pad0[0x7C];
    void (*info_callback)(void *, s32, s32);
} SslContext;

typedef struct {
    u8 pad0[8];
    SslMethod *method;
    u8 padC[0x24];
    s32 state;
    u8 pad34[0x20];
    Ssl3State *s3;
    u8 pad58[0x58];
    SslSession *session;
    u8 padB4[0xC];
    void (*info_callback)(void *, s32, s32);
    u8 padC4[0x18];
    SslContext *ctx;
} SslConnection;

/* Notifies the state callback, updates the connection state, and computes the handshake result. */
s32 ssl3_finish_mac(void *arg)
{
    SslConnection *ctx = arg;
    s32 saved = ctx->state;
    s32 mode;
    s32 state;
    void (*callback)(void *, s32, s32);
    u8 *label;
    s32 length;

    if (saved & 0x2000) {
        mode = 0x21;
        state = 0x11A0;
    } else {
        mode = 0x11;
        state = 0x11C0;
    }
    callback = 0;
    if (ctx->info_callback != 0) {
        callback = ctx->info_callback;
    } else if (ctx->ctx->info_callback != 0) {
        callback = ctx->ctx->info_callback;
    }
    if (callback != 0) {
        ctx->state = state;
        callback(ctx, 0x1001, 1);
        ctx->state = saved;
    }
    if (ctx->s3->key_block == 0) {
        ctx->session->cipher = ctx->s3->new_cipher;
        if (!ctx->method->enc_methods->setup_key_block(ctx)) {
            return 0;
        }
    }
    if (!ctx->method->enc_methods->change_cipher_state(ctx, mode)) {
        return 0;
    }
    if ((ctx->state & 0x1000) || (ctx->s3->flags & 0x10)) {
        label = ctx->method->enc_methods->server_finished_label;
        length = ctx->method->enc_methods->server_label_length;
    } else {
        label = ctx->method->enc_methods->client_finished_label;
        length = ctx->method->enc_methods->client_label_length;
    }
    return ctx->method->enc_methods->final_finish_mac(ctx, ctx->s3->md5_digest, ctx->s3->sha1_digest, label, length, ctx->s3->finish_mac) != 0;
}
