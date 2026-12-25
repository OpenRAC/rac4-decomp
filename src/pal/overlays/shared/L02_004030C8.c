/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* The data of the object: its full size, its present size, the speed, its kind and a count of frames. */
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    s16 fC;
    s16 fE;
} Vars;

/* A moby: its state and the data of its class. */
typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

/* The settings of a kind of object; f20 scales how fast it goes. */
typedef struct {
    u8 pad00[0x20];
    f32 f20;
    u8 pad24[0x28 - 0x24];
} Kind;

extern s32 D_00222B9C;
extern Kind D_L02_0039D600[];
extern s32 des_method_crypt_block(Moby *, Vars *);
extern void func_00474368(void *, s32, s32);
extern void func_0046C6B0(void *);
extern void func_00449A28(void *, void (*)(), void *);
extern s32 timer_tick_short(s16 *);
extern void func_004E2EF0(s32, s32, void *);
extern void func_L02_00403C88(u8 *);

/* Grows the object in state 1, shrinks it in state 2 until it is removed, and draws it while it has a size. */
void func_L02_004030C8(Moby *moby) {
    Vars *vars = moby->vars;
    f32 change;

    if (moby->f20 == 0 && !des_method_crypt_block(moby, vars)) {
        return;
    }
    switch (moby->f20) {
    case 1: {
        f32 part = vars->f0 * 0.13078438f;

        change = part * vars->f8;
        vars->f4 += change;
        if (vars->f4 >= vars->f0) {
            vars->f4 = vars->f0;
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2: {
        f32 a, b;

        a = vars->f0 * 0.008496755f;
        a *= vars->f8;
        b = D_L02_0039D600[vars->fC].f20 * 0.018000001f;
        change = a * D_L02_0039D600[vars->fC].f20;
        change = change < b ? b : change;
        vars->f4 -= change;
        if (vars->f4 <= 0.0f) {
            vars->f4 = 0.0f;
            if (vars->fE == 0) {
                func_0046C6B0(moby);
                return;
            }
        }
        break;
    }
    }
    if (vars->f4 > 0.0f) {
        func_00449A28(&D_00222B9C, func_L02_00403C88, moby);
    }
    if (vars->fE != 0 && timer_tick_short(&vars->fE)) {
        if (vars->f0 >= 0.7f) {
            func_004E2EF0(1, 0, moby);
        } else {
            func_004E2EF0(0, 0, moby);
        }
    }
}
