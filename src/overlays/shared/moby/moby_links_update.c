/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    void *class_data;
    u8 pad28[0xC0 - 0x28];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
} Tie;

typedef union {
    vu0_q basis[4];
    struct {
        f32 f00[7];
        f32 f1C;
        f32 f20[3];
        s32 size;
        f32 f30[3];
        f32 scale;
    } word;
} Shrub;

typedef struct {
    vu0_q center;
    u8 pad10[0x1A - 0x10];
    u8 kind;
    u8 pad1B[0x20 - 0x1B];
} Bounds;

typedef struct Link {
    vu0_q basis[4];
    f32 *angle;
    Moby *parent;
    s16 index;
    u8 last;
    u8 bone;
    u8 flags;
    u8 copy;
    u8 period;
    u8 phase;
} Link;

extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void link_pose_combine(Link *, vu0_q *, vu0_q *);
extern void matrix_get_euler_angles(vu0_q *, f32 *);
extern void link_world_position(vu0_q *, Link *, vu0_q *, vu0_q *, vu0_q *);
extern void moby_update_bounds(Moby *);
extern void tie_bounds_update(s32, s32);
extern Moby *moby_array;
extern Tie *level_tie_matrices;
extern Shrub *D_00223604;
extern Bounds *level_shrub_bounds;
extern s32 game_frame_count;
extern vu0_q *moby_link_bounds_offsets[];

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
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

static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    vu0_q x = from[0];
    vu0_q y = from[1];
    vu0_q z = from[2];

    to[0] = x;
    to[1] = y;
    to[2] = z;
}

static __inline__ void take_joint(vu0_q *basis, Moby *parent, s32 bone) {
    vu0_q joint[4];

    moby_joint_world_matrix(parent, bone, joint);
    copy_rows(basis, joint);
}

static __inline__ void angles_of(const vu0_q *basis, f32 *angle) {
    vu0_q rows[4];

    rows[0] = basis[0];
    rows[1] = basis[1];
    rows[2] = basis[2];
    vu0_store_axis(&rows[3]);
    matrix_get_euler_angles(rows, angle);
}

static __inline__ f32 length(const vu0_q *v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_slot_xyz(vu0_square(*v), vu0_ones(), saved), saved));
}

/* Places every object of a link list by the object that carries it, or by a joint of the link's own parent, then
 * brings each object's bounds or visibility up to date. */
void moby_links_update(Moby *source, Link *links) {
    vu0_q basis[3];
    vu0_q position;
    Link *link;

    if (links->last == 0) {
        return;
    }
    if (links->copy != 0) {
        mem_copy_quadword_pairs(basis, source->basis, sizeof(basis));
    } else {
        euler_basis(basis, source->angle);
    }
    position = source->position;
    position = vu0_set_w(position, vu0_w_bits(0));
    link = links;
    do {
        if (link->parent != 0) {
            take_joint(basis, link->parent, link->bone);
        }
        switch (link->flags & 3) {
        case 0: {
            Moby *moby = &moby_array[link->index];

            if (moby->class_data == 0) {
                euler_moby(moby, moby->angle);
            }
            link_pose_combine(link, basis, moby->basis);
            if (moby->class_data == 0) {
                angles_of(moby->basis, moby->angle);
            }
            break;
        }
        case 1:
            link_pose_combine(link, basis, level_tie_matrices[link->index].basis);
            break;
        case 2: {
            Shrub *shrub = (Shrub *)(link->index * sizeof(Shrub) + (u32)D_00223604);
            f32 kept = shrub->word.f1C;

            link_pose_combine(link, basis, shrub->basis);
            D_00223604[link->index].word.f1C = kept;
            break;
        }
        }
        switch (link->flags & 3) {
        case 0: {
            Moby *moby = &moby_array[link->index];

            link_world_position(&moby->position, link, &position, basis, moby->basis);
            break;
        }
        case 1: {
            Tie *tie = &level_tie_matrices[link->index];

            link_world_position(&tie->position, link, &position, basis, tie->basis);
            break;
        }
        case 2: {
            Shrub *shrub = &D_00223604[link->index];

            link_world_position(&shrub->basis[3], link, &position, basis, shrub->basis);
            break;
        }
        }
        switch (link->flags & 3) {
        case 0: {
            Moby *moby = (Moby *)(link->index * sizeof(Moby) + (u32)moby_array);

            if (moby->class_data != 0) {
                moby_update_bounds(moby);
            }
            break;
        }
        case 1: {
            s32 active = 0;

            if (link->period == 0) {
                active = 1;
            } else if (link->period == 0xFF) {
                active = 0;
            } else if (game_frame_count % link->period == link->phase) {
                active = 1;
            } else {
                active = 0;
            }
            tie_bounds_update(link->index, active);
            break;
        }
        case 2: {
            Shrub *shrub = &D_00223604[link->index];
            Bounds *bounds = &level_shrub_bounds[link->index];
            f32 scale;
            s32 x, y;

            scale = length(&shrub->basis[0]);
            scale += length(&shrub->basis[1]);
            scale *= 0.5f;
            x = (s32)(length(&shrub->basis[2]) * 4096.0f);
            y = (s32)(scale * 4096.0f);
            if (x > 0x10000) {
                x = 0x10000;
            }
            if (y > 0x10000) {
                y = 0x10000;
            }
            shrub->word.size = y | (x << 16);
            bounds->center = vu0_turn(*moby_link_bounds_offsets[bounds->kind], shrub->basis);
            bounds->center = vu0_scale(bounds->center, vu0_float_x(shrub->word.scale));
            bounds->center = vu0_add_xyz(bounds->center, shrub->basis[3]);
            break;
        }
        }
    } while ((link++)->last != 1);
}
