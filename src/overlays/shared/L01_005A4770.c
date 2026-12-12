#include "common.h"

extern u8 *func_005A3780(const u8 *);
extern void *func_L00_005F2FB8(void);
extern s32 D_0021DDB8[1];

typedef struct {
    s32 f0;
    const u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    u8 pad10[16];
} Type2;

extern Type1 D_003B7D50[];
extern Type2 D_003B7BB0[];

static __inline__ void clear_slot(Type1 *p) {
    p->f4 = 0;
    p->f0 = 0;
    p->f8 = -1;
    p->f10 = 0;
    p->fC = 0;
    p->f14 = -1;
}

// Clears expired slots and records a new entry unless a matching entry already exists.
void func_L01_005A4770(s32 arg0, const u8 *arg1, s32 arg2) {
    u8 *flags = func_L00_005F2FB8();
    s32 i;
    Type1 *best;
    u8 *rec;
    s32 val;

    if (flags[1] != 0) return;
    if (flags[0] == 0) return;
    if (flags[3] == 0) return;

    best = 0;
    for (i = 0; i < 8; i++) {
        s32 duration = D_003B7BB0[D_003B7D50[i].f0].fC;

        if ((D_003B7D50[i].f10 == 0 && duration > 0 && D_0021DDB8[0] - D_003B7D50[i].fC >= duration) ||
            D_0021DDB8[0] < D_003B7D50[i].fC) {
            clear_slot(&D_003B7D50[i]);
        }
        if (D_003B7D50[i].f0 == 0) {
            best = &D_003B7D50[i];
        } else {
            if (D_003B7D50[i].f0 == arg0 && D_003B7BB0[arg0].f9 != 0 && D_003B7D50[i].f4 == arg1) {
                return;
            }
            if (best == 0) {
                best = &D_003B7D50[i];
            } else if (best->f0 != 0) {
                if (D_003B7D50[i].fC < best->fC) {
                    best = &D_003B7D50[i];
                }
            }
        }
    }

    rec = func_005A3780(arg1);
    best->f0 = arg0;
    best->f8 = arg2;
    best->f4 = arg1;
    best->fC = D_0021DDB8[0];
    best->f10 = 0;
    val = -1;
    if (rec != 0) {
        val = *(s32 *)(rec + 0xC);
    }
    best->f14 = val;
}
