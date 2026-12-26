/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    Vec4 f10;
    u8 pad20[0xD0];
    vu0_q fF0;
} Moby;

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[4];
    s32 fC;
    f32 f10;
    f32 f14;
    s32 barred_surfaces;
    u8 pad1C[0xC];
    f32 f28;
    u8 pad2C[6];
    u8 f32;
    u8 f33;
    u8 pad34[0x20];
    void *platform;
    u8 pad58[0x18];
    s32 f70;
    u8 pad74[8];
    s32 f7C;
    u8 pad80[0x38];
    f32 move_speed;
    f32 speed;
    u8 padC0[0x10];
    f32 fD0;
    f32 fD4;
    u8 padD8[8];
    f32 fE0;
    f32 ground_height;
    s32 surface_type;
    u8 padEC[4];
    s32 ground_frames;
    s32 air_frames;
    u8 padF8[0x28];
    vu0_q velocity;
} Motion;

extern s32 game_frame_count;
extern Motion *moby_get_motion_vars(void *);
extern void platform_move_pose(void *, void *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 moby_motion_collide(void *, void *, s32);
extern s32 func_00488828(Moby *);
extern void moby_motion_find_ground(void *, void *, vu0_q *, f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* A position moved by one step. */
static __inline__ vu0_q moved(vu0_q step, vu0_q pos) {
    return vu0_add_xyz(pos, step);
}

/* Is the ground under the mover of a kind that it may not enter? */
static __inline__ s32 is_barred(Motion *mover, f32 z, f32 slack) {
    s32 barred = 0;

    if (z <= mover->ground_height + slack && !(mover->f0 & 0x80)) {
        barred = (mover->barred_surfaces >> mover->surface_type) & 1;
    }
    return barred;
}

/* Moves an object by one step over the ground: stops it in front of edges, slopes and barred ground, sets it down, and counts its frames on the ground and in the air. */
s32 moby_motion_move(Moby *moby, vu0_q move, f32 speed) {
    Motion *motion = moby_get_motion_vars(moby);
    f32 old, slack;
    s32 loose, air;

    if (motion == 0) {
        return 0;
    }
    if (motion->f33 == 0) {
        return 0;
    }
    if (motion->f32 != 0) {
        return 0;
    }
    if (motion->f70 >= game_frame_count) {
        return 0;
    }
    if (motion->f4 & 0x100000) {
        return 0;
    }
    if (motion->f4 & 0x100) {
        return 0;
    }
    old = motion->speed;
    if (motion->platform != 0) {
        platform_move_pose(moby, motion->platform, moby->f10.q, &moby->fF0, &moby->f10.q, &moby->fF0);
    }
    motion->velocity = move;
    motion->move_speed = motion->speed = length(move);
    motion->fD0 = motion->fD4 = speed;
    if (!(motion->f0 & 0x400)) {
        moby_motion_collide(moby, motion, 0);
    }
    slack = 0.1f;
    loose = func_00488828(moby) == 0;
    if (loose) {
        slack = 0.0f;
    }
    if (!(motion->f0 & 0x800)) {
        vu0_q spot = moved(motion->velocity, moby->f10.q);
        vu0_q pos;
        s32 barred, edge, steep, low;
        f32 height;

        moby_motion_find_ground(moby, motion, &spot, 0.0f);
        barred = is_barred(motion, moby->f10.f[2], slack);
        edge = 0;
        pos = moby->f10.q;
        height = motion->ground_height;
        if (!loose && motion->ground_frames != 0 && (motion->f0 & 2) && height < vec_z(pos) - motion->f14) {
            edge = 1;
        }
        steep = 0;
        if (!loose && motion->ground_frames != 0 && (motion->f0 & 2) && motion->fE0 > motion->f28 && height < vec_z(pos)) {
            steep = 1;
        }
        height = motion->f10;
        low = moby->f10.f[2] + height < motion->ground_height;
        if (barred || edge || low || steep) {
            motion->speed = 0.0f;
            moby_motion_find_ground(moby, motion, &moby->f10.q, motion->speed);
        } else {
            moby->f10.q = spot;
        }
    } else {
        moby->f10.q = moved(motion->velocity, moby->f10.q);
    }
    air = motion->ground_height + slack < vec_z(moby->f10.q);
    if ((u8)air) {
        motion->ground_frames = 0;
        motion->air_frames++;
    } else {
        moby->f10.q = vu0_set_z(moby->f10.q, vu0_float_x(motion->ground_height));
        motion->air_frames = 0;
        motion->ground_frames++;
        if (motion->fE0 < motion->f28) {
            motion->f7C = 0;
        }
    }
    if (motion->ground_frames == 1) {
        motion->f4 |= 0x800;
    }
    if (motion->speed != old || motion->ground_frames == 1 || motion->air_frames == 1) {
        motion->fC = 1;
    }
    motion->speed = 0.0f;
    motion->f4 |= 0x100000;
    return 1;
}
