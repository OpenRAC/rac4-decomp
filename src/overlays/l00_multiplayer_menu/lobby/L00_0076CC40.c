/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

extern s32 mp_session[];
extern void func_L00_0076D1D0(u8 *list, u8 *node);
extern void func_L00_0076D320(u8 *node);

typedef struct T1 {
    s32 f0;
    u8 *f4;
} T1;

static inline u8 *func_L00_0076CC40_get(T1 *list, s32 i) {
    u8 *r = 0;
    if (i < list->f0) {
        r = list->f4 + i * 0xD8;
    }
    return r;
}

/* Updates the pool's file requests: while the flag at net+0x11E is set every record is advanced,
   otherwise every record still in use is released. Returns 1. */
s32 func_L00_0076CC40(T1 *pool) {
    s32 i;
    u8 *p;

    if (*(u8 *)(*(s32 *)(mp_session[0] + 0x64) + 0x11E) != 0) {
        for (i = 0; i < pool->f0; i++) {
            func_L00_0076D320(func_L00_0076CC40_get(pool, i));
        }
    } else {
        for (i = 0; i < pool->f0; i++) {
            p = func_L00_0076CC40_get(pool, i);
            if (*(s32 *)p != 0) {
                func_L00_0076D1D0((u8 *)pool, p);
            }
        }
    }
    return 1;
}
