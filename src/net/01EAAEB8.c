/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA9550(s32 *arg0, s64 arg1);
extern s32 func_01EA95C0(s32 *arg0);
extern void *D_1B23C8[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E[2];
    s32 f30;
} Ent;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2[2];
    u16 f4;
    u8 f6[2];
    u8 f8;
    u8 f9[3];
    s32 fC;
} Key;

/* Finds the table entry matching the key, or claims a free one and fills it in. */
Ent *func_01EAAEB8(s32 a, s32 b, s32 c, Key *k) {
    s32 *tbl = (s32 *)D_1B23C8;
    Ent *ent = 0;
    u32 slot = -1;
    Ent *e;
    s32 *p;
    u32 i;

    if (tbl[0] == 0 && (func_01EA9550(tbl, 0x3400) != 0 || tbl[0] == 0)) {
        return 0;
    }
    i = 0;
    do {
        e = (Ent *)D_1B23C8[0] + i;
        if (e->f0 != 0) {
            if (e->f18 == a && e->f1C == b && e->f20 == c && e->f8 == k->f8 && e->f4 == k->f4 && e->fC == k->fC) {
                if (e->f2C == k->f0) {
                    if (e->f2D == k->f1) {
                        ent = e;
                        break;
                    }
                }
            }
        } else if (slot == -1) {
            slot = i;
        }
        i++;
    } while (i < 256);
    if (ent == 0) {
        if (slot != -1) {
            ent = (Ent *)D_1B23C8[0] + slot;
            p = &ent->f30;
            func_0011A518(ent, 0, 0x34);
            ent->f0 = 1;
            ent->f18 = a;
            ent->f1C = b;
            ent->f20 = c;
            ent->f2C = k->f0;
            ent->f2D = k->f1;
            ent->f4 = k->f4;
            ent->f8 = k->f8;
            ent->fC = k->fC;
            func_01EA9550(p, (u32)ent->fC);
            if (*p == 0) {
                func_01EA95C0(p);
                ent->f0 = 0;
                ent = 0;
            }
        }
    }
    return ent;
}
