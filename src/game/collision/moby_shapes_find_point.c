/* cflags: -mvu0-use-vf0-vf8 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    s16 type;
    s16 f2;
    s32 f4;
    s32 point_id;
    s16 joint;
    s16 fE;
    f32 from[4];
    f32 to[4];
} MobyShapeHit;

typedef struct {
    s32 count;
    u8 pad4[0x2C];
    u8 spots[1];
} SpotList;

typedef struct {
    vu0_q c[3];
    u8 pad30[0x10];
} Pose;

typedef struct {
    u8 pad0[0x58];
    Pose *poses;
    u8 pad5C[0x64];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q place;
    vu0_q normal;
    u8 pad20[0x10];
    Moby *source;
    u8 pad34[4];
    u16 id;
    u8 pad3A[4];
    s8 index;
} Search;

extern SpotList *moby_build_volumes(Moby *);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The first point of a spot. */
static __inline__ vu0_q first_of(MobyShapeHit *spot) {
    return join(vu0_load_pair(spot->from[0], spot->from[1]), vu0_load_pair(spot->from[2], spot->from[3]));
}

/* The second point of a spot. */
static __inline__ vu0_q last_of(MobyShapeHit *spot) {
    return join(vu0_load_pair(spot->to[0], spot->to[1]), vu0_load_pair(spot->to[2], spot->to[3]));
}

/* The number of spots of a list. */
static __inline__ s32 count_of(SpotList **list) {
    return (*list)->count;
}

/* The dot product of two vectors. */
static __inline__ f32 dot_of(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Says whether a position lies in the ball of a spot. */
static __inline__ u8 is_in_ball(const vu0_q *position, MobyShapeHit *spot) {
    vu0_q away = vu0_sub_xyz(*position, first_of(spot));
    s32 outside = spot->from[3] * spot->from[3] < dot_of(away, away);

    if ((u8)outside) {
        return 0;
    }
    return 1;
}

/* Says whether a position lies in the capsule of a spot; its way from the axis goes to *away. */
static __inline__ u8 is_in_capsule(const vu0_q *position, MobyShapeHit *spot, vu0_q *away) {
    vu0_q from = first_of(spot);
    vu0_q to = last_of(spot);
    vu0_q line = vu0_sub_xyz(to, from);
    vu0_q saved[1];
    s32 acc;
    f32 over, under, place, part;
    f32 distance;

    saved[0] = vu0_sum_acc(vu0_mul(vu0_sub_xyz(*position, from), line), vu0_ones(), acc);
    over = vu0_read_x(saved[0]);
    saved[0] = vu0_sum_after(vu0_mul(line, line), vu0_ones(), acc);
    under = vu0_read_x(saved[0]);
    place = over / under;
    place = place > 1.0f ? 1.0f : place;
    part = place < 0.0f ? 0.0f : place;
    *away = vu0_sub_xyz(*position, vector_lerp(from, to, part));
    distance = length_of(*away);
    if (distance < 0.0f) {
        return 0;
    }
    if (part == -1.0f) {
        return 0;
    }
    if (distance - lerp_float(spot->from[3], spot->to[3], part) > 0.0f) {
        return 0;
    }
    return 1;
}

/* Turns the three rows of m by the three of by, in place. */
static __inline__ void turn_rows(vu0_q *m, const vu0_q *by) {
    vu0_q a = m[0], b = m[1], c = m[2];
    vu0_q x = by[0], y = by[1], z = by[2];
    s32 acc;

    m[0] = vu0_turn_row(a, x, y, z, acc);
    m[1] = vu0_turn_row(b, x, y, z, acc);
    m[2] = vu0_turn_row(c, x, y, z, acc);
}

/* Turns a place back into the frame of a joint of a posed moby. */
static __inline__ void to_joint(vu0_q *place, Moby *moby, s32 joint) {
    Pose *pose = &moby->poses[joint];

    if (pose != 0) {
        vu0_q m[3], turned[3];
        s32 acc;

        m[0] = pose->c[0];
        m[1] = pose->c[1];
        m[2] = pose->c[2];
        turn_rows(m, moby->basis);
        vu0_transpose3(turned, m);
        *place = vu0_turn4_row(*place, turned[0], turned[1], turned[2], vu0_unit_r(), acc);
    }
}

/* Looks for the ball or capsule of the source that a position lies in; keeps its index, its joint, the way out and the
 * place in the joint's frame. Returns 1 when there is one. */
s32 moby_shapes_find_point(const vu0_q *position, Search *search) {
    SpotList *list;
    MobyShapeHit *spot;
    s32 i;

    if (search->source == 0) {
        return 0;
    }
    list = moby_build_volumes(search->source);
    if (list == 0) {
        return 0;
    }
    spot = (MobyShapeHit *)list->spots;
    for (i = 0; i < count_of(&list); i++) {
        if (spot->type == 0) {
            if (is_in_ball(position, spot)) {
                vu0_q normal, middle;

                middle = first_of(spot);
                search->index = i;
                search->id = spot->point_id;
                normal = vu0_sub_xyz(*position, middle);
                vu0_normalize(&normal);
                search->normal = normal;
                search->place = vu0_sub_xyz(*position, first_of(spot));
                to_joint(&search->place, search->source, spot->point_id);
                return 1;
            }
            spot = (MobyShapeHit *)((u8 *)spot + 0x20);
        } else if (spot->type == 1) {
            vu0_q away;

            if (is_in_capsule(position, spot, &away)) {
                vu0_q normal;

                search->index = i;
                search->id = spot->joint;
                normal = away;
                vu0_normalize(&normal);
                search->normal = normal;
                search->place = vu0_sub_xyz(*position, first_of(spot));
                to_joint(&search->place, search->source, spot->joint);
                return 1;
            }
            spot = (MobyShapeHit *)((u8 *)spot + 0x30);
        }
    }
    return 0;
}
