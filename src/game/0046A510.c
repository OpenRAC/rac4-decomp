#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 f9;
    u8 padA[2];
} Type1;

typedef struct {
    Type1 f0[64];
    u8 f300;
    u8 pad301[3];
} Type2;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} Type3;

extern u8 D_1F87F0[];
extern void func_0046A9E8(s32 arg0, s32 arg1);
extern void *func_0054A998(s32 arg0);
extern s32 func_0054AA58(s32 arg0);
extern s32 func_0054AAD8(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);
extern s32 func_0054ABE8(s32 arg0);
extern s32 func_0054AC20(s32 arg0);

/* Recomputes the status bits of slot arg0 from its entries. */
void func_0046A510(s32 arg0) {
    Type2 *e;
    s32 f;

    if ((u8)func_0054ABE8(func_0054AAD8(arg0))) {
        ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 |= 1;
    }
    e = ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0));
    f = e->f300;
    if (!((f >> 1) & 1)) {
        if ((u8)func_0054AC20(func_0054AAD8(arg0))) {
            e->f300 |= 2;
        }
    } else if (arg0 == 1 || arg0 == 0x15) {
        s32 a = 1;
        s32 b = 1;

        s32 i = 0;
        do {
            Type3 *p = func_0054A998(func_0054AB08(arg0, i));
            Type1 *q = ((Type1 *)((arg0 - 1) % 20 * 0x304 + i * 0xC + (s32)D_1F87F0));
            s32 f8 = q->f8;
            if (((f8 >> 1) & 1) && p->f14 == 0 && q->f9 == 0) {
                a = 0;
                break;
            }
        } while (++i < 64);
        for (i = 0; i < 64; i++) {
            Type3 *p;
            Type1 *q;
            if (!a) {
                b = 0;
                break;
            }
            p = func_0054A998(func_0054AB08(arg0, i));
            q = ((Type1 *)(i * 0xC + (arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0));
            {
                s32 f8 = q->f8;
                if (!((f8 >> 1) & 1)) {
                    continue;
                }
            }
            if (p->f14 == 1 && p->f18 == 0 && q->f9 == 0) {
                b = 0;
                break;
            }
        }
        if (a) {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 |= 8;
        } else {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 &= ~8;
        }
        if (b) {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 |= 0x10;
        } else {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 &= ~0x10;
        }
    } else if (!((f >> 3) & 1)) {
        s32 ok = 1;
        s32 n = func_0054AA58(func_0054AAD8(arg0));

        s32 i = 0;
        if (n > 0) {
            do {
                Type3 *p = func_0054A998(func_0054AB08(arg0, i));
                if (p->f14 == 0 && ((Type1 *)((arg0 - 1) % 20 * 0x304 + i * 0xC + (s32)D_1F87F0))->f9 == 0) {
                    ok = 0;
                    break;
                }
            } while (++i < n);
        }
        if (ok) {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 |= 8;
        }
    } else if (!((f >> 4) & 1)) {
        s32 ok = 1;
        s32 n = func_0054AA58(func_0054AAD8(arg0));

        s32 i = 0;
        if (n > 0) {
            do {
                Type3 *p = func_0054A998(func_0054AB08(arg0, i));
                if (p->f14 == 1 && p->f18 == 0 && ((Type1 *)((arg0 - 1) % 20 * 0x304 + i * 0xC + (s32)D_1F87F0))->f9 == 0) {
                    ok = 0;
                    break;
                }
            } while (++i < n);
        }
        if (ok) {
            ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300 |= 0x10;
        }
    }
    {
        s32 g = ((Type2 *)((arg0 - 1) % 20 * 0x304 + (s32)D_1F87F0))->f300;
        if ((g >> 1) & 1) {
        s32 n = func_0054AA58(func_0054AAD8(arg0));
        s32 i;

        for (i = 0; i < n; i++) {
            func_0046A9E8(arg0, i);
        }
        }
    }
}
