/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q out[3];
    vu0_q origin;
    vu0_q in[3];
    vu0_q pad70;
} Frame;

typedef struct {
    u8 pad0[0x1CC];
    s32 frame;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern Frame *level_cuboids[2];
extern f32 rand_range(f32, f32);
extern s32 rand_int_excluding(s32, s32);

/* 1, or -1 with the bit set. */
static __inline__ f32 side(s32 bit) {
    f32 s = 1.0f;
    if (bit) {
        s = -1.0f;
    }
    return s;
}

/* A random point in a moby's frame, mirrored to the side the moby is on. */
vu0_q mounted_gun_pick_point_in_cuboid(Moby *moby) {
    Frame *frame;
    vu0_q local;
    vu0_q out;
    vu0_q dir, offset;
    f32 x;
    f32 y;
    s32 flags;
    vu0_q origin;

    local = vu0_w_axis();
    out = vu0_w_axis();
    frame = &level_cuboids[0][moby->vars->frame];
    offset = vu0_sub_xyz(moby->position, frame->origin);
    local = vu0_turn_xyz_onto(local, offset, frame->in);
    x = rand_range(0.5f, 1.0f);
    y = rand_range(0.5f, 1.0f);
    dir = vu0_pack(vu0_pair_floats(x, y), vu0_pair_const(0, 0));
    flags = vu0_lane_x(local) < 0.0f;
    if (vu0_lane_y_plain(local) < 0.0f) {
        flags |= 2;
    }
    flags = rand_int_excluding(4, flags);
    dir = vu0_scale_x(dir, vu0_float_x(side(flags & 1)));
    dir = vu0_scale_y(dir, vu0_float_x(side(flags & 2)));
    origin = frame->origin;
    return vu0_add_xyz(origin, vu0_turn_xyz_onto(out, dir, frame->out));
}
