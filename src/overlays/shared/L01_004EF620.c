/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x10];
    f32 f24;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*f40)(Moby *);
} Hook;

typedef struct {
    u8 pad000[0x14];
    f32 f14;
    f32 f18;
    s16 f1C;
    u8 f1E;
    u8 f1F;
    s32 f20;
    f32 f24;
    u8 pad028[8];
    f32 f30;
    u8 pad034[6];
    u8 f3A;
    u8 f3B;
    u8 pad03C[4];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 pad044[4];
    s32 f48;
    Hook *f4C;
    u8 pad050[0x3A0];
    vu0_q f3F0;
    vu0_q f400;
} Vars;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[4];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0x24];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
};

extern vu0_q D_00242380;

extern Moby *func_L01_00588BC0(s32);
extern void func_00453608(void *, s32, s32);
extern Moby *func_0046B930(s32, s32);
extern Hook *func_0046D428(s32, s32, s32);
extern void func_L01_005A8680(Moby *, Moby *);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern s32 func_00445488(void);
extern void func_004706F0(Moby *);
extern s32 func_L01_004EEE78(Moby *, Vars *);
extern void func_L01_004EF488(Moby *, Vars *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_L01_004EF8F8(Moby *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* Creates or reuses the shield object of a moby at its place and sets up its record; 0 if it has nothing to stand on. */
Moby *func_L01_004EF620(Moby *moby) {
    Moby *shield;
    Vars *vars;
    Hook *hook;

    if (moby->fBC == 0x2722) {
        shield = func_L01_00588BC0(0x2736);
    } else {
        shield = func_L01_00588BC0(0x2039);
    }
    if (shield != 0) {
        func_00453608(shield->fAC, 0, 0x440);
    } else if (moby->fBC == 0x2722) {
        shield = func_0046B930(0x2736, 0x440);
        if (shield == 0) {
            return 0;
        }
    } else {
        shield = func_0046B930(0x2039, 0x440);
        if (shield == 0) {
            return 0;
        }
    }
    vars = shield->fAC;
    hook = func_0046D428(moby->fBC, 0, 0x48);
    vars->f4C = hook;
    shield->fB8 = moby;
    func_L01_005A8680(shield, moby);
    shield->f70 = shield->f24->f24 * (moby->f70 / moby->f24->f24);
    shield->f10 = moby->f10;
    shield->fF0 = moby->fF0;
    shield->fC0[0] = moby->fC0[0];
    shield->fC0[1] = moby->fC0[1];
    shield->fC0[2] = moby->fC0[2];
    shield->f30 = moby->f30;
    shield->f32 = moby->f32;
    shield->f31 = 1;
    shield->f38 = moby->f38;
    qzero_r(hook->f40(moby));
    vars->f3F0 = 0;
    vars->f18 = 0.3f;
    vars->f3B = 0;
    vars->f40 = 0;
    vars->f48 = 0;
    vars->f14 = func_00473FE8(moby->f10, 0, 0, 1.0f, 64.0f);
    vars->f1C = func_00445488();
    vars->f400 = unit_of(D_00242380);
    vars->f30 = 1.0f;
    vars->f1E = 0;
    vars->f41 = 0;
    vars->f42 = 0;
    vars->f43 = 0;
    vars->f1F = 0;
    vars->f20 = 0;
    vars->f3A = 0;
    shield->f10 = vu0_set_z(shield->f10, vu0_float_x(vars->f14 + vars->f18));
    vars->f24 = vec_z(shield->f10);
    shield->f98 = shield->f24->f10;
    func_004706F0(shield);
    if (!func_L01_004EEE78(shield, vars)) {
        func_L01_004EF8F8(shield, 0);
        return 0;
    }
    func_L01_004EF488(shield, vars);
    func_00473A88(shield, 2, -1);
    shield->f34 |= 2;
    return shield;
}
