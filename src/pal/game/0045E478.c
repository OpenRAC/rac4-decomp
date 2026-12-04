#include "common.h"
#include "pal/record_001F1480.h"

typedef struct Tbl {
    u8 pad0[0xC];
    u16 xC;
    u8 padE[2];
} Tbl;

typedef struct Q {
    s32 x0;
} Q;

extern s32 D_0021EC98__pal;
extern u32 D_0021DAF0;
extern s32 D_0021E298__pal;
extern Q D_00222648__pal;
extern s32 D_00222468__pal;
extern Tbl *D_00222464__pal;
s32 D_00222460__pal = 0;
extern s32 D_002226C4__pal;

extern s32 func_0048ACE8(Q *q, s32 a, void *buf);
extern s32 func_0048ABD8(Q *q, s32 a, s32 b, s32 c, s32 d);
extern s32 func_0045EB78(s32 a);

// Queues a request for entry b of the table at D_001F1480 when the queue at D_00222648__pal is free, then updates that entry's counters.
s32 func_0045E478(s16 a, s16 b) {
    u8 buf[4];
    Type001F1480 *e;
    s32 f;
    s32 r;
    u32 g;

    if (D_0021EC98__pal > 0) {
        if (func_0048ACE8(&D_00222648__pal, D_00222468__pal, buf) != 0) {
            return 0;
        }
        if (D_002226C4__pal - D_00222460__pal < 0x33) {
            return 0;
        }
        e = &D_001F1480[b];
        if (e->f0 != 0) {
            return 0;
        }
        f = D_00222464__pal[func_0045EB78(a)].xC & 0x7FFF;
        r = func_0048ABD8(&D_00222648__pal, f, 2, 0, D_00222464__pal[func_0045EB78(a)].xC >> 15);
        D_00222468__pal = r;
        if (func_0048ACE8(&D_00222648__pal, r, buf) != 0) {
            D_00222460__pal = D_002226C4__pal;
            if (b >= 0) {
                if (e->f0 < 0xFFFF) {
                    e->f0 = e->f0 + 1;
                }
                g = D_0021DAF0;
                if (e->f4 < g) {
                    e->f4 = g;
                }
                e->f8 = e->f8 | (1 << ((D_0021E298__pal - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
