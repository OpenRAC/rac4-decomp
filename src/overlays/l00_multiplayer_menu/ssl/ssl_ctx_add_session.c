/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004CB8D0 */

typedef struct Type2 Type2;

typedef struct {
    u8 pad0[0x1C];
    Type2 *sessions;
    u8 pad20[0xC];
    void *session_list_tail;
    u8 pad30[0x3C];
    s32 cache_full_count;
} SslContext;

extern char str_ssl_sess_c[];
extern void *lh_insert(Type2 *table, void *key);
extern s32 crypto_lock(s32, s32, s32, s32);
extern s32 crypto_add_lock(void *, s32, s32, void *, s32);
extern s32 SSL_CTX_ctrl(SslContext *, s32, s32, void *);
extern s32 ssl_remove_session_locked(void *, void *);
extern void ssl_session_free(void *);
extern void ssl_session_list_add(void *, void *);

/* Adds a session to the context's cache, taking a reference on it, and drops the oldest entries
   while the cache is over its size limit. Returns 1 for a new session, 0 if an entry was already
   there. */
s32 SSL_CTX_add_session(SslContext *ctx, u8 *session)
{
    s32 added = 0;
    void *replaced;

    crypto_add_lock(session + 0x98, 1, 0xE, str_ssl_sess_c, 0x119);
    crypto_lock(9, 0xC, (s32)str_ssl_sess_c, 0x11B);
    replaced = lh_insert(ctx->sessions, session);
    if (replaced == 0) {
        ssl_session_list_add(ctx, session);
    }
    if (replaced != 0) {
        ssl_session_free(replaced);
        added = 0;
    } else {
        added = 1;
        if (SSL_CTX_ctrl(ctx, 0x2B, 0, 0) > 0) {
            while (SSL_CTX_ctrl(ctx, 0x14, 0, 0) > SSL_CTX_ctrl(ctx, 0x2B, 0, 0)) {
                void *oldest = ctx->session_list_tail;
                if (oldest != 0) {
                    if (!ssl_remove_session_locked(ctx, oldest)) {
                        break;
                    }
                    ctx->cache_full_count++;
                }
            }
        }
    }
    crypto_lock(0xA, 0xC, (s32)str_ssl_sess_c, 0x13F);
    return added;
}
