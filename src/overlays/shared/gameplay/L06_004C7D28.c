/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/game.h"
extern s32 explosion_spawn(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

typedef int u128 __attribute__((mode(TI)));

typedef struct Obj Obj;
typedef struct Type1 Type1;

typedef struct Vars {
    u8 pad00[0xE0];
    Obj *fE0[3];
    u8 fEC;
    u8 fED;
    u8 fEE;
    u8 padEF[9];
    s16 fF8;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    u128 f10;
    u8 pad20[0x8C];
    Vars *fAC;
} Moby;

extern PalEffectQuad D_L06_00222450;
extern void func_0047B320(Obj *, s32, u128, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern void moby_delete(Obj *obj);
extern s32 func_L00_0061FCC0(void);
extern void func_L06_004C8430(Type1 *arg0);
extern int moby_damage_sphere(void *, float, u128, int, float, float, int, int, int);
extern void func_L06_004C8068(int a1);

/* Removes the current part, then frees the moby with an effect when none is left. */
void func_L06_004C7D28(Moby *moby) {
    Vars *vars = moby->fAC;
    Obj *part;

    vars->fEE = 0;
    part = vars->fE0[vars->fF8];
    func_0047B320(part, -1, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, 0xB4, 0, 0, -1.0f, -1.0f, 1.0f, 1.0f, 0x23, 0, 3, 0, 0);
    moby_delete(part);
    vars->fE0[vars->fF8] = NULL;
    vars->fF8--;
    if (vars->fEC == 2) {
        func_L06_004C8430((Type1 *)func_L00_0061FCC0());
    } else if (vars->fEC == 1) {
        moby_damage_sphere(moby, 6.0f, moby->f10, 0x800, 1.0f, 1.0f, 0, 1, 0);
    }
    if (vars->fF8 < 0) {
        explosion_spawn(moby->f10, PAL_COLORED_EFFECT_ARGS(1.0f), D_L06_00222450);
        moby_delete((Obj *)moby);
    } else {
        func_L06_004C8068((s32)moby);
    }
}
