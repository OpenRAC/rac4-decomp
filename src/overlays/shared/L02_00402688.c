/* cflags: -ffast-math */
#include "common.h"

#define MIN2(a, b) ((a) < (b) ? (b) : (a))
typedef struct {
    f32 f0, f4, f8;
    s16 fC, fE;
} Vars;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
} Kind;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

extern Kind D_0039D600[];
extern s32 D_0022251C;
extern s32 func_L00_005314A0(Moby *, Vars *);
extern void func_00473A88(Moby *, s32, s32);
extern void func_0046BDD0(Moby *);
extern void func_004493E8(void *, void (*)(void), Moby *);
extern void func_L02_00403248(void);
extern s32 func_00453508(s16 *);
extern void func_004E1F90(s32, s32, Moby *);

/* Updates the charging shield: state 1 grows it, state 2 drains it and removes the object when spent. */
void func_L02_00402688(Moby *moby) {
    Vars *vars = moby->vars;
    f32 full, rate, step;

    if (moby->state == 0) {
        if (!func_L00_005314A0(moby, vars)) {
            return;
        }
    }
    switch (moby->state) {
    case 1:
        full = vars->f0;
        {
            f32 grow = full * 0.175f;

            grow *= vars->f8;
            vars->f4 += grow;
        }
        if (full <= vars->f4) {
            vars->f4 = full;
            func_00473A88(moby, 2, -1);
        }
        break;
    case 2:
        rate = vars->f0 * 0.0125f;
        full = vars->f8;
        step = rate * full;
        vars->f4 -= MIN2(step * D_0039D600[vars->fC].f20, D_0039D600[vars->fC].f20 * 0.015f);
        if (vars->f4 <= 0.0f) {
            vars->f4 = 0.0f;
            if (vars->fE == 0) {
                func_0046BDD0(moby);
                return;
            }
        }
        /* FAKEMATCH: step is not read again and this leaves no code; its mention in a second block makes flow count step as a
         * global register, so local-alloc ties the product above to the other factor. */
        if (step != 0.0f) {
            step = 0.0f;
        }
        break;
    }
    if (0.0f < vars->f4) {
        func_004493E8(&D_0022251C, func_L02_00403248, moby);
    }
    if (vars->fE != 0) {
        if (func_00453508(&vars->fE)) {
            if (0.7f <= vars->f0) {
                func_004E1F90(1, 0, moby);
            } else {
                func_004E1F90(0, 0, moby);
            }
        }
    }
}
