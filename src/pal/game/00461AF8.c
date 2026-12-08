#include "common.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 *fC;
    u8 pad10[0x20];
} Type1;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[4];
} Type2;

typedef struct {
    Type2 *start;
    Type2 *end;
} Type3;

extern Type1 D_0023FA80[];
extern s32 *D_0021DE2C;
extern Type3 D_00221E48__pal;
extern Type2 *D_00221EA0[];
extern s32 func_004E5A70(s16 *, s16 *, s32);
extern s32 func_004DF6D8(s16 *, s16 *, s32);
extern s32 func_004E57E0(s16 *, s16 *, s32);

static inline void set16(u16 *d, u16 v) {
    *d = v;
}

/* Flushes the three pending index ranges of slot a0 and clears them. */
void func_00461AF8(s32 a0) {
    Type1 *e = &D_0023FA80[a0];
    s32 i;
    s32 j;
    s16 *p;
    Type2 *dst;

    if (e->fC != 0) {
        func_004E5A70(e->fC + e->f0, e->fC + e->f0 + e->f2, a0);
        if (*D_0021DE2C >= 2) {
            for (i = 1; i < *D_0021DE2C; i++) {
                dst = D_00221EA0[i];
                p = e->fC + e->f0;
                for (j = 0; j < e->f2; j++) {
                    set16(&dst[*p].f1A, D_00221E48__pal.start[*p].f1A);
                    p++;
                }
            }
        }
        e->f0 = 0;
        e->f2 = 0;
        func_004DF6D8(e->fC + e->f4, e->fC + e->f4 + e->f6, a0);
        e->f4 = 0;
        e->f6 = 0;
        func_004E57E0(e->fC + e->f8, e->fC + e->f8 + e->fA, a0);
        e->f8 = 0;
        e->fA = 0;
    }
}
