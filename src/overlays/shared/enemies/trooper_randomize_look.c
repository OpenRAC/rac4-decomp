/* cflags: -ffast-math */

#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int quad __attribute__((mode(TI)));

typedef union {
    s32 word;
    s16 half[2];
} Parts;

typedef struct {
    u8 pad0[0x2C8];
    f32 floor;
    u8 pad2CC[0x68];
    s32 f334;
    s32 f338;
    s32 f33C;
    u8 pad340[0x158];
    f32 speed;
    Parts parts;
    u8 pad4A0[0x1D];
    u8 shown;
    u8 pad4BE[0x1F];
    u8 rare;
    u8 pad4DE[2];
    quad home;
} Vars;

typedef struct {
    u8 pad0[0x10];
    quad position;
    u8 pad20[0x54];
    s16 mask;
    u8 pad76[0x36];
    Vars *vars;
} Moby;

extern f32 death_height;
extern void moby_unit_enable(Moby *);
extern s32 moby_set_anim_mask_bit(Moby *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);

/* The height 10 below z, or the limit if that is lower. */
static __inline__ f32 floor_below(f32 z, f32 limit) {
    f32 floor = z - 10.0f;

    return limit < floor ? limit : floor;
}

/* Sets up an object: remembers its place, picks its parts, speed and one of its two variants at random, and shows only the
 * part that belongs to the variant. The empty loop is on the disc. */
void trooper_randomize_look(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i, wait, mask;

    vars->home = moby->position;
    moby_unit_enable(moby);
    vars->f33C = 3;
    vars->f334 = 0;
    i = rand_int(0, 4);
    vars->parts.word = (1 << i) | (1 << (rand_int(0, 3) + 16));
    if (rand_range(0.0f, 1.0f) < 0.1f) {
        vars->parts.word = vars->parts.half[1] << 16;
    }
    mask = vars->parts.half[0] | (vars->parts.half[1] << 5);
    moby->mask = mask;
    vars->rare = rand_range(0.0f, 1.0f) < 0.1f;
    for (wait = 0; wait < 6; wait++) {
    }
    vars->shown = rand_int(1, 2);
    vars->speed = rand_range(1.7f, 2.3f);
    vars->floor = floor_below(vu0_lane_z(moby->position), vu0_load_f(&death_height));
    for (i = 1; i < 4; i++) {
        moby_set_anim_mask_bit(moby, i, vars->shown == i);
    }
}
