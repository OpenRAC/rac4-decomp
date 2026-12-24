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

extern Type1 D_0023F980[];
extern s32 *D_0021DDA4;
extern Type2 *D_00221D48;
extern Type2 *D_00221DA0[];
extern s32 func_004E4B48(s16 *, s16 *, s32);
extern s32 func_004DE778(s16 *, s16 *, s32);
extern s32 func_004E48B8(s16 *, s16 *, s32);

static inline void set16(u16 *d, u16 v) {
    *d = v;
}

/* Flush the three pending index ranges of slot a0 and clear them. */
void func_004612B8(s32 a0) {
    Type1 *e = &D_0023F980[a0];
    s32 i;
    s32 j;
    s16 *p;
    Type2 *dst;

    if (e->fC != 0) {
        func_004E4B48(e->fC + e->f0, e->fC + e->f0 + e->f2, a0);
        if (*D_0021DDA4 >= 2) {
            for (i = 1; i < *D_0021DDA4; i++) {
                dst = D_00221DA0[i];
                p = e->fC + e->f0;
                for (j = 0; j < e->f2; j++) {
                    set16(&dst[*p].f1A, D_00221D48[*p].f1A);
                    p++;
                }
            }
        }
        e->f0 = 0;
        e->f2 = 0;
        func_004DE778(e->fC + e->f4, e->fC + e->f4 + e->f6, a0);
        e->f4 = 0;
        e->f6 = 0;
        func_004E48B8(e->fC + e->f8, e->fC + e->f8 + e->fA, a0);
        e->f8 = 0;
        e->fA = 0;
    }
}
