/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x10];
    u8 f30;
    u8 pad31[0x7B];
    Vars *fAC;
} Moby;

extern Moby *moby_spawn(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void shot_light_update(void *);

/* Makes a marker object a little above the place, tied to the given player and kind. */
s32 func_L01_004FF498(vu0_q place, s32 kind, s32 player) {
    Moby *moby = moby_spawn(0x2760, 0x10);
    Vars *vars;

    if (moby == NULL) {
        return 0;
    }
    vars = moby->fAC;
    moby->f10 = place;
    moby->f10 = vu0_add_z(moby->f10, vu0_const_x(0x3F266666));
    moby->f30 = 0xFF;
    vars->f8 = kind;
    vars->f4 = player;
    vars->f0 = 0;
    moby_set_state(moby, 1, -1);
    shot_light_update(moby);
    return 1;
}
