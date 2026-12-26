/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x24 - 0x20];
    Class *type;
    u8 pad28[0x30 - 0x28];
    u8 update_dist;
    u8 f31;
    s16 draw_dist;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    struct PathChainVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    s32 count;
    u8 pad04[0x10 - 0x4];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad00[0x10];
    Path *path;
} Track;

typedef struct PathChainVars {
    s32 f0;
    Moby *parts[63];
    Track *track;
} PathChainVars;

extern Moby *moby_spawn(s32, s32);
extern void func_00476C38(Moby *);
extern f32 math_atan2(f32, f32);
extern void moby_update_bounds(Moby *);

/* The rotation matrix of three angles; the program also leaves ACC to the caller. */
static __inline__ void euler_basis(Moby *part, const f32 *angle, s32 *carry) {
    s32 acc;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_lanes_xy(vu0_c60_acc(angle[0], vf15, acc), sc);
    sx = sc[0];
    cx = sc[1];
    vu0_lanes_xy(vu0_c60_acc(angle[1], vf15, acc), sc);
    sy = sc[0];
    cy = sc[1];
    vu0_lanes_xy(vu0_c60_acc(angle[2], vf15, acc), sc);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
    *carry = acc;
}

/* The length of a vector behind a program that wrote ACC. */
static __inline__ f32 length_acc(vu0_q v, s32 acc) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_after(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(root);
}

/* The length of a vector's x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

static __inline__ vu0_q away(vu0_q from, vu0_q to) {
    return vu0_sub_xyz(to, from);
}

/* Scales a link to a part of a length and keeps its thickness. */
static __inline__ void stretch(Moby *link, f32 length, f32 part) {
    vu0_q *basis = link->basis;
    f32 thin = 1.0f / (length * part);

    link->scale = link->type->scale * length * part;
    basis[1] = vu0_scale_xyz(basis[1], vu0_float_x(thin));
}

/* Lays a chain of links along a path: one object per piece, turned to the next point and stretched to reach it. */
void path_chain_create(Moby *self) {
    PathChainVars *vars = self->vars;
    Path *path = vars->track->path;
    s32 i;

    for (i = 0; i < path->count - 1; i++) {
        Moby *moby = moby_spawn(0x1A7B, 0);

        if (moby != 0) {
            vu0_q *point = &path->points[i];
            vu0_q delta;
            f32 length;
            s32 carry;

            moby->update_dist = 0;
            moby->f31 = 1;
            moby->draw_dist = 0x40;
            func_00476C38(moby);
            moby->position = point[0];
            moby->flags |= 0x104;
            delta = away(point[0], point[1]);
            moby->angle[2] = math_atan2(vec_x(delta), vec_y(delta));
            moby->angle[1] = -math_atan2(length_xy(delta), vec_z(delta));
            euler_basis(moby, moby->angle, &carry);
            length = length_acc(delta, carry);
            if (i != path->count - 2) {
                stretch(moby, length, 1.1f);
            } else {
                stretch(moby, length, 0.9f);
            }
            moby->flags |= 1;
            moby->f31 = 0;
            moby_update_bounds(moby);
        }
        vars->parts[i] = moby;
    }
}
