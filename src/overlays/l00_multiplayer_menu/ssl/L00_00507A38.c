/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004CBC38 (src/levels/39_multiplayer_menu/L39_004CB730.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

typedef struct SslRemoveSessionLockedView { u8 pad[0x8C]; s32 not_resumable; } SslRemoveSessionLockedView;
struct S;
/* OpenSSL ssl_sess.c timeout(): lh_delete, SSL_SESSION_list_remove, remove_session_cb, SSL_SESSION_free */
typedef struct SslSessionTimeoutView {
    u8 pad0[0x44];
    void (*remove_session)(struct SslSessionTimeoutView *, void *);
} SslSessionTimeoutView;
typedef struct SslSessionTimeoutView2 {
    SslSessionTimeoutView *ctx;
    s32 time;
    s32 cache;
} SslSessionTimeoutView2;
typedef struct Sess {
    u8 pad0[0x8C];
    s32 not_resumable;
    u8 pad90[0xA0 - 0x90];
    s32 timeout;
    u8 padA4[4];
    s32 time;
} Sess;

extern SslRemoveSessionLockedView *lh_delete(s32);
extern void ssl_session_list_remove(struct S *, struct S *);
extern void func_L00_00507938(void *session);
extern s32 ssl_time_new(void);
extern void func_L00_00520F70(s32, s32, s32, s32);
extern s32 func_L00_00520FC0(s32, s32);
extern void func_L00_00520F68(s32);

/* Remove session during a cache sweep if its expiry is at or before the
 * cutoff time. */
void func_L00_00507A38(Sess *session, SslSessionTimeoutView2 *sweep)
{
    s32 expiry;
    s32 comparison;

    expiry = ssl_time_new();
    func_L00_00520F70(expiry, session->time, session->timeout, 0);
    comparison = func_L00_00520FC0(expiry, sweep->time);
    func_L00_00520F68(expiry);
    if (comparison <= 0) {
        ((void *(*)(s32, void *))lh_delete)(sweep->cache, session);
        ssl_session_list_remove((struct S *)sweep->ctx, (struct S *)session);
        session->not_resumable = 1;
        if (sweep->ctx->remove_session != 0) {
            sweep->ctx->remove_session(sweep->ctx, session);
        }
        ((s32 (*)(void *))func_L00_00507938)(session);
    }
}
