/* cflags: @divpad -mvu0-use-vf0-vf6 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    vu0_q f0;
    u8 pad10[0x10];
    union {
        vu0_q q;
        f32 lanes[4];
    } offset;
    vu0_q *corners;
    u8 pad34[0x20];
    s32 f54;
    u8 corner_count;
    u8 touching_corners[3];
    u8 touching_count;
    u8 pad5D[3];
    s32 f60;
} DebrisPieceVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    DebrisPieceVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 current_level;
extern s32 D_00221348;
extern s32 packet_buffers[];
extern s32 display_list_cursor;
extern s32 packet_buffer_size;
extern s32 packet_buffer_index;
extern vu0_q coll_hit_point[];
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern s32 coll_segment_test_triangles(vu0_q *, vu0_q *, s32, s32);
extern s32 rand_below(s32);
extern void packet_wait_flags(s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The dot product of a vector and the vector at b. */
static __inline__ f32 dot_with(vu0_q a, const vu0_q *b) {
    return dot(a, *b);
}

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* How far an axis points up. */
static __inline__ f32 height_of(vu0_q axis) {
    vu0_q up = up_axis();

    return dot(axis, up);
}

/* The way from one point to the point at to. */
static __inline__ vu0_q way_to(const vu0_q *to, vu0_q from) {
    return vu0_sub_xyz(*to, from);
}

/* A vector scaled to length 1; a zero vector stays zero, and so does one that is not solid. */
static __inline__ vu0_q unit_of(vu0_q v, s32 solid) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize_if(p, solid);
    return r;
}

/* Stores the unit vector of v. */
static __inline__ void set_unit(vu0_q *out, vu0_q v, s32 solid) {
    *out = unit_of(v, solid);
}

/* Whether a piece rests: its flags say so at once, when it points up, or by chance. */
static __inline__ u8 idle(DebrisPieceVars *vars) {
    struct {
        u8 on;
    } skip;

    skip.on = 0;

    if ((vars->f60 & 1) || ((vars->f60 & 2) && height_of(vars->f0) > 0.0f) || ((vars->f60 & 8) && rand_below(3) != 0) ||
        ((vars->f60 & 4) && rand_below(2) != 0)) {
        skip.on = 1;
    }
    return skip.on;
}

/* Whether a corner is among those that touch the ground already. */
static __inline__ s32 touches(DebrisPieceVars *vars, s32 corner) {
    s32 found = 0;
    s32 k;

    for (k = 0; k < vars->touching_count; k++) {
        if (vars->touching_corners[k] == corner) {
            found = 1;
            break;
        }
    }
    return found;
}

/* Tests the corners of a piece against the ground, except those that touch it already. Pushes the piece back
   out at the first one that went through and returns its index, or returns -1. */
s32 moby_debris_piece_collide_corners(Moby *moby) {
    DebrisPieceVars *pvars = moby->pvars;
    vu0_q middle, corner, past;
    s32 kind, nearby, corner_index;
    s32 solid, back;
    f32 depth;

    if (idle(pvars)) {
        return -1;
    }
    middle = vu0_turn(pvars->offset.q, moby->basis);
    middle = vu0_add_xyz(middle, moby->position);
    D_00221348 = packet_buffers[packet_buffer_index] + packet_buffer_size - 0x8000;
    if (D_00221348 < display_list_cursor) {
        packet_wait_flags(1);
        D_00221348 = packet_buffers[1 - packet_buffer_index] + packet_buffer_size - 0x8000;
    }
    switch (current_level) {
    case 0x2A:
    case 0x2D:
        kind = 0xB20;
        break;
    case 0x29:
        kind = 0xD20;
        break;
    default:
        kind = 0x20;
        break;
    }
    nearby = coll_sphere_push(&middle, kind | 0x42, pvars->f54, pvars->offset.lanes[3]);
    if (nearby != 0) {
        solid = 1;
        for (corner_index = 0; corner_index < pvars->corner_count; corner_index++) {
            if (!touches(pvars, corner_index)) {
                corner = vu0_turn(pvars->corners[corner_index], moby->basis);
                corner = vu0_add_xyz(corner, moby->position);
                if (coll_segment_test_triangles(&middle, &corner, nearby, 0) != 0) {
                    past = way_to(&corner, coll_hit_point[0]);
                    set_unit(&coll_hit_point[2], coll_hit_point[2], solid);
                    back = 1;
                    depth = dot_with(past, &coll_hit_point[2]);
                    /* FAKEMATCH: a test that leaves no code. Its label ends a path of the first cse pass, so that the resize makes
                     * its ones again; loop.c then moves them out of the loop beside those of the normalize, as on the disc. */
                    if (back) {
                        depth = -depth;
                    } else {
                        depth = 0.0f;
                    }
                    past = vu0_resize_at(&coll_hit_point[2], depth);
                    moby->position = vu0_add_xyz(moby->position, past);
                    return corner_index;
                }
            }
        }
    } else {
        pvars->touching_count = 0;
    }
    return -1;
}
