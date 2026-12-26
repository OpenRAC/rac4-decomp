/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q start_position, heading, velocity, f30;
    s32 f40;
    f32 spin_step, f48;
    s32 f4C, f50;
    f32 f54;
    s32 f58;
    u8 f5C, f5D, f5E, f5F;
    s32 f60, f64, f68;
} SpinningSparkVars;

typedef struct {
    vu0_q bounding_sphere, position;
    u8 state, group_index, class_slot, alpha;
    u8 pad24[0xC];
    u8 f30, f31;
    s16 f32_;
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    SpinningSparkVars *pvars;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern f32 rand_range_pal(f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Spawns a spinning shot at a point, with a heading on the ground plane and two colours in random order. */
Moby *spinning_spark_spawn_l06(Moby *owner, vu0_q pos, vu0_q dir, s32 first, s32 second, vu0_q arg5, f32 turns, f32 size) {
    Moby *moby = moby_spawn_pal(0x11B7, 0x80);

    if (moby != NULL) {
        SpinningSparkVars *vars;

        moby->f30 = owner->f30;
        vars = moby->pvars;
        moby->f32_ = owner->f30;
        moby->state = 0;
        vars->f48 = size;
        vars->spin_step = turns * 6.2831855f / 50.333332f;
        vars->f54 = rand_range_pal(0.5f, 1.0f) * 0.020000001f;
        vars->f30 = arg5;
        moby->position = pos;
        vars->start_position = pos;
        vars->heading = dir;
        vars->velocity = dir;
        vars->heading = vu0_set_z(vars->heading, vu0_const_x(0));
        vars->heading = unit_of(vars->heading);
        moby->f31 = 0;
        moby->mode_flags |= 1;
        vars->f5D = first;
        vars->f5E = second;
        moby->alpha = 0x7F;
        if (rand_below_pal(2)) {
            u8 t = vars->f5D;

            vars->f5D = vars->f5E;
            vars->f5E = t;
        }
        vars->f68 = 0x7F7F7F7F;
    }
    return moby;
}
