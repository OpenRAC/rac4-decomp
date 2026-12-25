/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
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

extern char D_004ACE68[];
extern void *func_L00_004F8A38(Type2 *table, void *key);
extern s32 crypto_lock(s32, s32, s32, s32);
extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern s32 SSL_CTX_ctrl(SslContext *, s32, s32, void *);
extern s32 ssl_remove_session_locked(void *, void *);
extern void func_L00_00507938(void *);
extern void func_L00_00507CE0(void *, void *);

/* Adds a session to the context's cache, taking a reference on it, and drops the oldest entries
   while the cache is over its size limit. Returns 1 for a new session, 0 if an entry was already
   there. */
s32 SSL_CTX_add_session(SslContext *ctx, u8 *session)
{
    s32 added = 0;
    void *replaced;

    func_L00_004FAAF0(session + 0x98, 1, 0xE, D_004ACE68, 0x119);
    crypto_lock(9, 0xC, (s32)D_004ACE68, 0x11B);
    replaced = func_L00_004F8A38(ctx->sessions, session);
    if (replaced == 0) {
        func_L00_00507CE0(ctx, session);
    }
    if (replaced != 0) {
        func_L00_00507938(replaced);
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
    crypto_lock(0xA, 0xC, (s32)D_004ACE68, 0x13F);
    return added;
}
