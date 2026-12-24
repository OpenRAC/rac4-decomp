#include "common.h"
#include "vu0.h"

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_01E9E630(s32 *);
extern void func_01E9E668(s32, s32 *);

extern s32 D_0021DE10;

struct S {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x218 - 0xC];
    s32 f218;
    s32 f21C;
    u8 pad220[0x2D8 - 0x220];
    s32 f2D8;
    u8 pad2DC[0x7F4 - 0x2DC];
    s32 f7F4;
};
extern struct S D_00172160;

/* How long ago the last value came; 0 when none has come yet. */
static __inline__ s32 since(struct S *p, s32 now) {
    if (p->f2D8 == 0) {
        return 0;
    }
    return now - p->f2D8;
}

/* Keeps the game clock in step with the server's: records when the last value came and takes a new one when it has moved. */
void func_0015AC30(void) {
    s32 v;
    s32 time;
    s32 now;
    s32 elapsed;
    struct S *sync;

    v = D_0021DE10;
    if (v > 0 && (u32)(v - 0x29) >= 0x28 && v != 0x1A0A && v != 0x25EC) {
        D_00172160.f2D8 = func_0012FEB0(func_0012E370(), 0x24000);
        return;
    }
    if (D_00172160.f8 == 0) {
        func_01E9E630(&time);
    } else {
        func_01E9E668(D_00172160.f8, &time);
    }
    now = func_0012FEB0(func_0012E370(), 0x24000);
    elapsed = since(&D_00172160, now);
    sync = &D_00172160;
    if (D_00172160.f0 >= 10) {
        if (time < sync->f21C || elapsed + 100 < time - sync->f21C) {
            sync->f7F4 = time;
        } else if (__builtin_abs(time - sync->f21C - elapsed) > 10) {
            D_00172160.f7F4 = time;
        }
    }
    D_00172160.f2D8 = now;
    D_00172160.f218 = time;
}
