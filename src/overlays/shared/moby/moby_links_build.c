/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1C];
    s32 *joints;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0xC0 - 0x36];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Tie;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    s32 f40;
    Moby *parent;
    s16 index;
    u8 state;
    u8 joint;
    u8 kind;
    u8 f4D;
    u8 period;
    u8 phase;
} MobyLink;

extern s32 rand_int(s32, s32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern s32 nearest_matrix_find(Moby *, vu0_q (*)[4], s32, vu0_q, vu0_q, vu0_q *, vu0_q *);
extern s16 **tie_group_members;
extern s32 tie_group_count;
extern s16 **moby_link_shrub_groups;
extern s32 moby_link_shrub_group_count;
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern Tie *D_00223604;
extern Tie *level_tie_matrices;
extern s16 *moby_group_lists[];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ void inverse_turn(vu0_q *out, const f32 *angle) {
    vu0_q rows[3];
    vu0_q m[4];

    euler_basis(m, angle);
    m[3] = vu0_axis_w();
    rows[0] = m[0];
    rows[1] = m[1];
    rows[2] = m[2];
    vu0_transpose(m, m);
    out[0] = m[0];
    out[1] = m[1];
    out[2] = m[2];
}

static __inline__ void euler_moby(Moby *moby, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q q;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    q = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sx = sc[0];
    cx = sc[1];
    q = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sy = sc[0];
    cy = sc[1];
    q = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void multiply(vu0_q *out, const vu0_q *m, const vu0_q *a) {
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q p = a[0], q = a[1], r = a[2];
    s32 acc;

    out[0] = vu0_turn_row(x, p, q, r, acc);
    out[1] = vu0_turn_row(y, p, q, r, acc);
    out[2] = vu0_turn_row(z, p, q, r, acc);
}

static __inline__ void place(vu0_q *out, const vu0_q *point, const vu0_q *origin, const vu0_q *m) {
    *out = vu0_sub_xyz(*point, *origin);
    *out = vu0_turn(*out, m);
}

/* Builds the links of a moby: the members of a group of mobys, of ties and of shrubs, each with its place and turn as
 * seen from the moby, or from the nearest joint of a parent. The last link is marked. */
void moby_links_build(Moby *moby, MobyLink *links, s32 limit, s32 moby_group, s32 tie_group, s32 shrub_group, s32 stagger_period, Moby *parent) {
    vu0_q joints[40][4];
    vu0_q inverse[3];
    vu0_q origin;
    s32 joint_count;
    s32 count;
    s32 n;

    if (limit <= 0) {
        links->state = 0;
        return;
    }
    if (moby_group == -1 && tie_group == moby_group && shrub_group == tie_group) {
        links->state = 0;
        return;
    }
    joint_count = 0;
    for (n = 39; n != -1; n--) {
    }
    if (parent != 0) {
        s32 *joints_of = parent->class_data->joints;
        s32 i;

        if (joints_of != 0) {
            joint_count = *joints_of;
        }
        if (joint_count == 0 || joint_count > 40) {
            return;
        }
        for (i = 0; i < joint_count; i++) {
            moby_joint_world_matrix(parent, i, joints[i]);
        }
        parent->flags |= 1;
        parent->f31 = 0;
    }
    count = 0;
    inverse_turn(inverse, moby->angle);
    origin = moby->position;
    if (moby_group != -1 && moby_group < moby_group_last_index) {
        s16 *list = moby_group_lists[moby_group];

        if (list != 0) {
            s32 j = 0;
            MobyLink *link = &links[count];

            do {
                s32 index = (u16)list[j] & 0x7FFF;
                Moby *member = &moby_array[index];

                if (count >= limit) {
                    goto done;
                }
                link->index = index;
                link->state = 2;
                link->kind = 0;
                link->f40 = 0;
                if (parent != 0) {
                    link->parent = parent;
                    if (link->joint == 255) {
                        link->joint = nearest_matrix_find(parent, joints, joint_count, member->position,
                                                               member->basis[0], &origin, inverse);
                    }
                }
                place(&link->position, &member->position, &origin, inverse);
                if (member->class_data == 0) {
                    euler_moby(member, member->angle);
                }
                multiply(link->basis, member->basis, inverse);
                member->flags |= 0x104;
                count++;
                link++;
            } while (list[j++] >= 0);
        }
    }
    if (tie_group != -1) {
        s32 phase = 0;

        if (stagger_period > 0) {
            phase = rand_int(0, stagger_period);
        }
        if (tie_group < tie_group_count) {
            s16 *list = tie_group_members[tie_group];

            if (list != 0) {
                s32 j = 0;

                do {
                    s32 index = (u16)list[j] & 0x7FFF;
                    Tie *member = &level_tie_matrices[index];
                    u8 period;

                    if (count >= limit) {
                        goto done;
                    }
                    links[count].kind = 1;
                    links[count].index = index;
                    links[count].state = 2;
                    links[count].f40 = 0;
                    if (parent != 0) {
                        links[count].parent = parent;
                        if (links[count].joint == 255) {
                            links[count].joint = nearest_matrix_find(parent, joints, joint_count, member->position,
                                                                   member->basis[0], &origin, inverse);
                        }
                    }
                    if (stagger_period <= 0) {
                        if (stagger_period < 0) {
                            period = 255;
                            links[count].period = period;
                        } else {
                            period = 0;
                            links[count].period = period;
                        }
                    } else {
                        period = stagger_period + 1;
                        links[count].period = period;
                        links[count].phase = phase;
                        phase = (phase + 1) % links[count].period;
                    }
                    place(&links[count].position, &member->position, &origin, inverse);
                    multiply(links[count].basis, member->basis, inverse);
                    count++;
                } while (list[j++] >= 0);
            }
        }
    }
    if (shrub_group != -1 && shrub_group < moby_link_shrub_group_count) {
        s16 *list = moby_link_shrub_groups[shrub_group];

        if (list != 0) {
            s32 j = 0;

            do {
                s32 index = (u16)list[j] & 0x7FFF;
                Tie *member = &D_00223604[index];

                if (count >= limit) {
                    goto done;
                }
                links[count].index = index;
                links[count].kind = 2;
                links[count].state = 2;
                links[count].f40 = 0;
                place(&links[count].position, &member->position, &origin, inverse);
                multiply(links[count].basis, member->basis, inverse);
                count++;
            } while (list[j++] >= 0);
        }
    }
done:
    if (count != 0) {
        links[count - 1].state = 1;
    } else {
        links->state = 0;
    }
}
