/* cflags: */
/* C from the PAL source 0045E478.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/record_001F1480.h"
extern Type001F1480 D_001F1400[];

typedef struct Tbl {
    u8 pad0[0xC];
    u16 xC;
    u8 padE[2];
} Tbl;

typedef struct Q {
    s32 x0;
} Q;

extern s32 D_0021F358;
extern u32 D_0021DA70;
extern s32 D_0021DE10;
extern Q D_002214D0;
extern s32 D_00221388;
extern Tbl *D_00221384;
s32 D_00221380 = 0;
extern s32 D_00221534;

extern s32 func_0048A230(Q *q, s32 a, void *buf);
extern s32 func_0048A120(Q *q, s32 a, s32 b, s32 c, s32 d);
extern s32 func_0045E360(s32 a);

// Queues a request for entry b of the table at D_001F1400 when the queue at D_002214D0 is free, then updates that entry's counters.
s32 func_0045DC60(s16 a, s16 b) {
    u8 buf[4];
    Type001F1480 *e;
    s32 f;
    s32 r;
    u32 g;

    if (D_0021F358 > 0) {
        if (func_0048A230(&D_002214D0, D_00221388, buf) != 0) {
            return 0;
        }
        if (D_00221534 - D_00221380 < 0x3D) {
            return 0;
        }
        e = &D_001F1400[b];
        if (e->f0 != 0) {
            return 0;
        }
        f = D_00221384[func_0045E360(a)].xC & 0x7FFF;
        r = func_0048A120(&D_002214D0, f, 2, 0, D_00221384[func_0045E360(a)].xC >> 15);
        D_00221388 = r;
        if (func_0048A230(&D_002214D0, r, buf) != 0) {
            D_00221380 = D_00221534;
            if (b >= 0) {
                if (e->f0 < 0xFFFF) {
                    e->f0 = e->f0 + 1;
                }
                g = D_0021DA70;
                if (e->f4 < g) {
                    e->f4 = g;
                }
                e->f8 = e->f8 | (1 << ((D_0021DE10 - 1) % 20)) | 0x80000000;
            }
            return 1;
        }
    }
    return 0;
}
