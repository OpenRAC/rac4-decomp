#include "common.h"

typedef struct {
    u8 b[4];
} Type0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
} TypeSub;

typedef struct {
    TypeSub f0[64];
    u8 f300;
    u8 pad301[3];
} TypeElem;

extern void func_0046A510(s32);
extern Type0 D_0021F1B8[];
extern TypeElem D_1F87F0[];

s32 D_0021F1A8 = 0;
s32 D_0021F1AC = 0;

/* Polls 16 slots via func_0046A510 and records newly set status bitmasks in D_0021F1A8 and D_0021F1AC. */
void func_0046A360(void) {
    Type0 arr = D_0021F1B8[0];
    s32 mask = 0;
    s32 i, j, k;

    for (i = 0; i < 4; i++) {
        TypeSub *sub = &D_1F87F0[0].f0[arr.b[i]];
        s32 v = sub->f8;
        if ((v >> 1) & 1) {
            mask |= 1 << i;
        }
    }
    D_0021F1A8 = 0;
    for (j = 1; j < 16; j++) {
        TypeElem *e = &D_1F87F0[(j - 1) % 20];
        s32 v1 = e->f300;
        s32 prev = (v1 >> 1) & 1;
        func_0046A510(j);
        if (!prev) {
            s32 v2 = e->f300;
            if ((v2 >> 1) & 1) {
                D_0021F1A8 |= 1 << j;
            }
        }
    }
    func_0046A510(1);
    D_0021F1AC = 0;
    for (k = 0; k < 4; k++) {
        if ((((mask >> k) ^ 1) & 1)) {
            TypeSub *sub = &D_1F87F0[0].f0[arr.b[k]];
            s32 v = sub->f8;
            if ((v >> 1) & 1) {
                D_0021F1AC |= 1 << k;
            }
        }
    }
}
