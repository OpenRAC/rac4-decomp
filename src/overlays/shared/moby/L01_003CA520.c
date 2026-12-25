/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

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

extern s32 level_asset_load[];
extern Table *D_00222BF4;
extern s32 D_00222BF8;
extern void moby_set_state(void *, s32, s32);

static __inline__ f32 square(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones());

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Hides the moby, finds its entry by number or, when the number is -1, by being within 0.5 units
   of its position, and sets its state according to whether the stored level value matches. */
void func_L01_003CA520(Type2 *moby) {
    Type1 *vars = moby->fAC;
    s32 i;

    moby->f98 = 0;
    moby->f34 |= 1;
    moby->f31 = 0;
    if (vars->f0 != -1) {
        vars->f100 = &D_00222BF4->e[vars->f0];
    } else {
        for (i = 0; i < D_00222BF8; i++) {
            Table *table;

            do {
                table = D_00222BF4;
            } while (0);
            if (square(vu0_sub_xyz(table->e[i].f10->f10, moby->f10)) < 0.25f) {
                vars->f100 = &D_00222BF4->e[i];
                break;
            }
        }
    }
    if (level_asset_load[0] == vars->f10C) {
        moby_set_state(moby, 1, -1);
    } else {
        moby_set_state(moby, 3, -1);
    }
}
