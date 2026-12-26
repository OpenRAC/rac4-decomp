#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[7];
    u8 particle_count;
    u8 f20;
    u8 pad21[0x1F];
    s32 particles[1];
} HealUnitVars;
typedef struct {
    u8 pad0[0xAC];
    HealUnitVars *vars;
} Moby;
extern void func_L00_005CBF20(s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_00607960(s32);
extern s32 main_heal_unit_short;

/* Frees the particles and the handle at +0x14 held by a heal unit, then sets state 3 if it is
   the first unit and removes the moby otherwise. */
void heal_unit_release(Moby *moby) {
    HealUnitVars *vars = moby->vars;
    s32 i;

    for (i = 0; i < vars->particle_count; i++) {
        if (vars->particles[i] != 0) {
            func_L00_00607960(vars->particles[i]);
            vars->particles[i] = 0;
        }
    }
    if (vars->f14 >= 0) {
        func_L00_005CBF20(vars->f14);
        vars->f14 = -1;
    }
    if (main_heal_unit_short == (s32)moby) {
        ((HealUnitVars *)moby)->f20 = 3;
    } else {
        func_L00_005DD4A0(moby);
    }
}
