/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004CBC38. */
#include "common.h"
#include "names/pal/levels.h"

struct S_004CBE68;
typedef struct S_004CBAA8_Item { u8 pad[0x8C]; s32 f8C; } S_004CBAA8_Item;
struct S_004CBE68;
extern S_004CBAA8_Item *lh_delete(s32);
extern void ssl_session_list_remove(struct S_004CBE68 *, struct S_004CBE68 *);
extern void func_L00_00507E38();

typedef struct S_004CBC38 {
    u8 pad0[0x44];
    void (*f44)(struct S_004CBC38 *, void *);
} S_004CBC38;

typedef struct P {
    S_004CBC38 *ctx;
    s32 time;
    s32 cache;
} P;

typedef struct Sess {
    u8 pad0[0x8C];
    s32 not_resumable;
    u8 pad90[0xA0 - 0x90];
    s32 timeout;
    u8 padA4[4];
    s32 time;
} Sess;

extern s32 ssl_time_new(void);
extern void func_L00_00521470(s32, s32, s32, s32);
extern s32 func_L00_005214C0(s32, s32);
extern void ssl_time_now(s32);

void func_L00_00507F38(Sess *s, P *p)
{
    s32 t;
    s32 c;

    t = ssl_time_new();
    func_L00_00521470(t, s->time, s->timeout, 0);
    c = func_L00_005214C0(t, p->time);
    ssl_time_now(t);
    if (c <= 0) {
        ((void *(*)(s32, void *))lh_delete)(p->cache, s);
        ssl_session_list_remove((struct S_004CBE68 *)p->ctx, (struct S_004CBE68 *)s);
        s->not_resumable = 1;
        if (p->ctx->f44 != 0) {
            p->ctx->f44(p->ctx, s);
        }
        ((s32 (*)(void *))func_L00_00507E38)(s);
    }
}
