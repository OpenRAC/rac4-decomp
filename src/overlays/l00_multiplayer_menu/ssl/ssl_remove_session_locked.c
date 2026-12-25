/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CBAA8). */
typedef struct SslCachedSession { u8 pad[0x8C]; s32 not_resumable; } SslCachedSession;
typedef struct SslCacheContext {
    u8 pad[0x1C];
    s32 sessions;
    u8 pad20[0x24];
    void (*remove_session_cb)(struct SslCacheContext *, SslCachedSession *);
} SslCacheContext;
struct Type2;
extern SslCachedSession *lh_delete(s32);
extern void ssl_session_list_remove(struct Type2 *, struct Type2 *);
extern void func_L00_00507938();

/* Deletes a session from the context's cache and list, marks it not resumable, calls the
   context's remove callback and frees it. Returns 1 if it was in the cache; the caller holds the
   lock. */
s32 ssl_remove_session_locked(void *ctx_, void *session) {
    SslCacheContext *ctx = ctx_;
    s32 removed = 0;
    SslCachedSession *cached = lh_delete(ctx->sessions);

    if (cached != 0) {
        removed = 1;
        ssl_session_list_remove(ctx_, session);
    }
    if (removed != 0) {
        cached->not_resumable = 1;
        if (ctx->remove_session_cb != 0) {
            ctx->remove_session_cb(ctx, cached);
        }
        func_L00_00507938(cached);
    }
    return removed;
}
