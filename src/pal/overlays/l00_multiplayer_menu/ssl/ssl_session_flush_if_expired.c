/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004CBC38. */
#include "common.h"
#include "names/pal/levels.h"

struct S_004CBE68;
typedef struct S_004CBAA8_Item { u8 pad[0x8C]; s32 f8C; } S_004CBAA8_Item;
struct S_004CBE68;
extern S_004CBAA8_Item *lh_delete_ntsc(s32);
extern void ssl_session_list_remove(struct S_004CBE68 *, struct S_004CBE68 *);
extern void ssl_session_free();

typedef struct S_004CBC38 {
    u8 pad0[0x44];
    void (*f44)(struct S_004CBC38 *, void *);
} S_004CBC38;

typedef struct SslSessionTimeoutView2 {
    S_004CBC38 *ctx;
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

extern s32 ssl_time_new(void);
extern void ssl_time_add(s32, s32, s32, s32);
extern s32 ssl_time_cmp(s32, s32);
extern void crypto_free_level(s32);

void ssl_session_flush_if_expired(Sess *s, SslSessionTimeoutView2 *p)
{
    s32 t;
    s32 c;

    t = ssl_time_new();
    ssl_time_add(t, s->time, s->timeout, 0);
    c = ssl_time_cmp(t, p->time);
    crypto_free_level(t);
    if (c <= 0) {
        ((void *(*)(s32, void *))lh_delete_ntsc)(p->cache, s);
        ssl_session_list_remove((struct S_004CBE68 *)p->ctx, (struct S_004CBE68 *)s);
        s->not_resumable = 1;
        if (p->ctx->f44 != 0) {
            p->ctx->f44(p->ctx, s);
        }
        ((s32 (*)(void *))ssl_session_free)(s);
    }
}
