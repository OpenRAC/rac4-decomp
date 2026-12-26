/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 p4[0x14];
    s32 moby;
    u8 p1C[4];
    vu0_q point;
    vu0_q f30;
    vu0_q normal;
} CollisionHit;

extern CollisionHit coll_hit;
extern s32 D_00221348;
extern s32 packet_buffers[];
extern s32 display_list_cursor[2];
extern s32 packet_buffer_size[2];
extern s32 packet_buffer_index[2];
extern void packet_wait_flags(s32);
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern s32 coll_sphere_collision_pieces(vu0_q *, s32, f32);
extern s32 coll_sphere_secondary_pieces(vu0_q *, s32, f32);
extern s32 coll_segment_test_offset_triangles(vu0_q *, vu0_q *, f32, s32);
extern s32 coll_sweep_sphere_piece_edges(vu0_q *, vu0_q *, f32, f32, s32);

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The square root of a sum of squares. */
static __inline__ f32 length_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

static __inline__ f32 distance_at(const vu0_q *a, vu0_q b) {
    return distance(*a, b);
}

/* Sweeps a sphere from one point to another and returns the fraction of the way to the first contact, 1 if there is none. */
f32 collision_sweep_sphere(vu0_q from, vu0_q to, s32 flags, s32 skip, f32 radius) {
    s32 acc;
    vu0_q away = vu0_sub_xyz(from, to);
    vu0_q middle = vu0_lerp_acc(from, to, vu0_const_x(0x3F000000), acc);
    s32 second = (flags >> 17) & 1;
    s32 first = (flags >> 16) & 1;
    f32 length = length_of(vu0_sum_acc(vu0_mul(away, away), vu0_ones(), acc));
    f32 fraction = 1.0f;
    f32 reach = radius + length * 0.5f;
    s32 count, i, piece;

    D_00221348 = packet_buffers[packet_buffer_index[0]] + packet_buffer_size[0] - 0x8000;
    if (D_00221348 < display_list_cursor[0] + 0x1000) {
        packet_wait_flags(1);
        D_00221348 = packet_buffers[1 - packet_buffer_index[0]] + packet_buffer_size[0] - 0x8000;
    }
    flags &= 0x2FB7;
    flags |= 0x1040;
    count = coll_sphere_push(&middle, flags, skip, reach);
    if (first) {
        s32 n = coll_sphere_collision_pieces(&middle, D_00221348, reach);
        count += n;
        D_00221348 -= n << 6;
    }
    if (second) {
        s32 n = coll_sphere_secondary_pieces(&middle, D_00221348, reach);
        count += n;
        D_00221348 -= n << 6;
    }
    if (count) {
        vu0_q *normal = &coll_hit.normal;

        *normal = 0;
        if (coll_segment_test_offset_triangles(&from, &to, radius, count)) {
            fraction = distance(coll_hit.point, from) / length;
            vu0_normalize(&coll_hit.normal);
        }
        piece = D_00221348;
        for (i = 0; i < count; i++) {
            if (coll_sweep_sphere_piece_edges(&from, &to, radius, fraction, piece)) {
                fraction = distance_at(&coll_hit.point, from) / length;
                vu0_normalize(&coll_hit.normal);
            }
            piece += 0x40;
        }
    }
    if (fraction < 1.0f) {
        vu0_q *q = &coll_hit.f30, *p = &coll_hit.point;

        *q = *p;
        *p = vu0_scale_xyz(q[1], vu0_float_x(-radius));
        *p = vu0_add_xyz(*p, *q);
        if (coll_hit.moby == coll_hit.f0) {
            coll_hit.moby = 0;
        }
    }
    return fraction;
}
