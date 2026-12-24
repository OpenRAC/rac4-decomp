/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Type3;

typedef struct {
    u8 pad0[0x10];
    Type3 *f10;
    u8 pad14[0xC];
} Type4;

typedef struct {
    s32 f0;
    u8 pad4[0xFC];
    Type4 *f100;
    u8 pad104[8];
    s32 f10C;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x11];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x10];
    Type1 *fAC;
} Type2;

typedef struct {
    Type4 *f0;
    s32 f4;
} Type5;


typedef struct {
    Type4 e[1];
} Table;

extern s32 D_001711A8[];
extern Table *D_00222BF4;
extern s32 D_00222BF8;
extern void func_00473A88(void *, s32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Hides the object, finds its entry by number or by place, and picks its state for the current map.
 * The do { } while (0) keeps the table of the search apart from the one read again for the entry found. */
void func_L01_003CA520(Type2 *self) {
    Type1 *vars = self->fAC;
    s32 i;

    self->f98 = 0;
    self->f34 |= 1;
    self->f31 = 0;
    if (vars->f0 != -1) {
        vars->f100 = &D_00222BF4->e[vars->f0];
    } else {
        for (i = 0; i < D_00222BF8; i++) {
            Table *table;

            do {
                table = D_00222BF4;
            } while (0);
            if (square(vu0_sub_xyz(table->e[i].f10->f10, self->f10)) < 0.25f) {
                vars->f100 = &D_00222BF4->e[i];
                break;
            }
        }
    }
    if (D_001711A8[0] == vars->f10C) {
        func_00473A88(self, 1, -1);
    } else {
        func_00473A88(self, 3, -1);
    }
}
