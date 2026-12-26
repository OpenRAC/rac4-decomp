/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004C47F8 */

extern char str_ssl_lib_c_3[];
extern s32 SSL_CTX_add_session(void *, void *);
extern s32 crypto_add_lock(void *, s32, s32, void *, s32);
extern void ssl_session_free(void *);
extern void ssl_ctx_flush_sessions(void *, s32);

typedef struct {
    char pad0[0x30];
    s32 session_cache_mode;
    char pad34[0x40 - 0x34];
    s32 (*new_session_callback)(void *, void *);
    char pad44[0x54 - 0x44];
    s32 connect_good_count;
    char pad58[0x60 - 0x58];
    s32 accept_good_count;
} SslContext;

typedef struct {
    char pad0[0x44];
    s32 session_id_length;
    char pad48[0x98 - 0x48];
    s32 references;
} SslSession;

typedef struct {
    char pad0[0x5C];
    s32 hit;
    char pad60[0xB0 - 0x60];
    SslSession *session;
    char padB4[0xDC - 0xB4];
    SslContext *ctx;
} SslConnection;

/* Updates the session cache and checks whether to flush it. */
void ssl_update_cache(SslConnection *arg0, s32 arg1) {
    s32 flags;

    if (arg0->session->session_id_length == 0) {
        return;
    }
    if ((arg0->ctx->session_cache_mode & arg1) && !arg0->hit
        && SSL_CTX_add_session(arg0->ctx, arg0->session)
        && arg0->ctx->new_session_callback != 0) {
        crypto_add_lock(&arg0->session->references, 1, 0xE, str_ssl_lib_c_3, 0x71F);
        if (!arg0->ctx->new_session_callback(arg0, arg0->session)) {
            ssl_session_free(arg0->session);
        }
    }
    flags = arg0->ctx->session_cache_mode;
    if (!(flags & 0x80) && (flags & arg1) == arg1) {
        if ((((arg1 & 1) ? arg0->ctx->connect_good_count : arg0->ctx->accept_good_count) & 0xFF) == 0xFF) {
            ssl_ctx_flush_sessions(arg0->ctx, 1);
        }
    }
}
