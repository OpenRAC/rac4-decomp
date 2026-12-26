/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x1C];
    f32 f1C;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

extern vu0_q coll_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Moves an object towards the surface under it, if there is one within reach. */
s32 homing_device_settle_to_surface(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q start, end;
    vu0_q step = unit_of(moby->basis[2]);

    step = vu0_scale_xyz(step, vu0_load_x(vars->f1C));
    step = vu0_scale_xyz(vu0_scale_xyz(step, vu0_const_x(0x3F800000)), vu0_const_x(0x3F800000));
    start = moby->position;
    end = vu0_sub_xyz(moby->position, step);
    if (coll_test_line(&start, &end, 2, 0, 0) != 0) {
        moby->position = vector_lerp(moby->position, vu0_add_xyz(coll_hit_point, step), 0.4f);
        return 1;
    }
    return 0;
}
