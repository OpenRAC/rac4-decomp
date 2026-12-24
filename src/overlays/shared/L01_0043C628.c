/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x50];
    u8 f50[5];
    u8 pad55[0x33];
    f32 f88;
    s32 f8C;
    u8 pad90[4];
    u8 f94[0x90];
    f32 f124;
    s32 f128;
    u8 pad12C[0x88];
    s32 f1B4;
    s32 f1B8[2];
    u8 f1C0[2];
    s16 f1C2;
    f32 f1C4;
    f32 f1C8;
    f32 f1CC;
    f32 f1D0;
    s32 f1D4;
    s32 f1D8;
} Vars;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Class;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[9];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u16 f36;
    u8 pad38[0x3C];
    u16 f74;
    u8 pad76[0x22];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
} Moby;

extern u8 D_0026B590[];
extern s32 D_003A63C0[];
extern void func_0046C1D8(Moby *, s32 *, s32 *);
extern void func_004706F0(Moby *);
extern s32 func_00473DE0(Moby *, s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_L01_005A37B8(Moby *, s32, s32, s32, void *);

/* An index that is not negative. */
static __inline__ s32 is_set(s32 index) {
    s32 zero;

    index = ~index;
    zero = 0;
    return index < zero;
}
/* Is this kind in the list of five? */
static __inline__ s32 is_listed(s64 kind) {
    s32 found = 0, i;

    for (i = 0; !found && i < 5; i++) {
        if (kind == D_003A63C0[i]) {
            found = 1;
        }
    }
    return found;
}

static __inline__ void set_kind(Moby *moby, Vars *vars, s32 kind) {
    s32 mask, count;
    s32 i;

    is_listed(kind);
    func_00473DE0(moby, kind);
    func_004706F0(moby);
    moby->f34 = (moby->f34 & ~4) | 0x4000;
    moby->f98 = moby->f24->f10;
    moby->f31 = 1;
    moby->f34 &= ~1;
    func_0046C1D8(moby, &mask, &count);
    moby->f74 = mask;
    for (i = 0; i < 2; i++) {
        vars->f1C0[i] = vars->f1B8[i] >= 0 && D_0026B590[vars->f1B8[i]] != 0xFF;
    }
}

/* Sets a target up: its kind, its health and its hit masks, placed on the ground, with no limit below 0. The search for the
 * kind in the list is made for nothing: its answer is not used. */
void func_L01_0043C628(Moby *moby) {
    Vars *vars = moby->fAC;
    s32 kind;

    func_L01_005A37B8(moby, 7, is_set(vars->f1D4), 1, vars->f94);
    moby->f36 |= 0x10;
    vars->f88 = vars->f1C8 * vars->f1C8;
    vars->f8C = vars->f1B4 > 0 ? 1 : 8;
    if (vars->f1B4 == 0) {
        vars->f1B4 = 0x2073;
    }
    kind = vars->f1B4;
    if (kind > 0) {
        if (kind != 0x20DE) {
            f32 ground = func_00473FE8(moby->f10, 0, 0, 0.5f, 32.0f);
            moby->f10 = vu0_set_z(moby->f10, vu0_float_x(ground - 0.2f));
        }
        kind = vars->f1B4;
        set_kind(moby, vars, kind);
        if (vars->f1D8 > 0) {
            vars->f128 = vars->f1D8;
        }
        if (vars->f128 < 2) {
            vars->f128 = 0x1E;
        }
        vars->f124 = vars->f128;
        if (vars->f1B4 == 0x2073 && vars->f50[0] == 0) {
            vars->f50[0] = 0xD8;
            vars->f50[1] = 0x99;
            vars->f50[2] = 0x72;
            vars->f50[3] = 0x4C;
            vars->f50[4] = 0x26;
        }
        vars->f1C2 = 0;
    }
    if (vars->f1D0 < 0.0f) {
        vars->f1D0 = 0.0f;
    }
    if (vars->f1C4 < 0.0f) {
        vars->f1C4 = 0.0f;
    }
    if (vars->f1CC < 0.0f) {
        vars->f1CC = 0.0f;
    }
}
