/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x80];
    u8 padA0[0x60];
} Place;

typedef struct {
    vu0_q offset;
    vu0_q angles;
    f32 scale;
    s32 place;
    s32 last;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void moby_set_state(Moby *, s32, s32);
extern s32 moby_array;

/* The vector (0, 0, 0, 0) from one pair of constants. */
static __inline__ vu0_q zero_pairs(void) {
    vu0_q pair = vu0_pair_const_q(0, 0);

    return pcpyld_asm(pair, pair);
}

/* Starts the object: its offset from its place, no turn, and full size. */
s32 extending_moby_init_l07(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars != 0) {
        if (vars->place >= 0) {
            Place *place = (Place *)moby_array + vars->place;

            vars->offset = vu0_sub_xyz(moby->position, place->position);
            vars->angles = zero_pairs();
            vars->scale = 1.0f;
        }
        vars->last = -1;
    }
    moby_set_state(moby, 1, -1);
    return 1;
}
