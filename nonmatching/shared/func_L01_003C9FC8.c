/* Not matching yet: SIZE ours 864 / disc 868 (tools/try_func.py func_L01_003C9FC8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
    struct Vars *vars;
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

typedef struct Vars {
    s32 f0;
    Moby *parts[63];
    Track *track;
} Vars;

extern Moby *func_0046B930(s32, s32);
extern void func_00476C38(Moby *);
extern f32 func_004539F0(f32, f32);
extern void func_004706F0(Moby *);

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_xy(vu0_mul(v, v)), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_slot_xyz(vu0_mul(v, v), vu0_ones(), &saved[0]), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* Lays a chain of links along a path: one object per piece, turned to the next point and stretched to reach it. */
void func_L01_003C9FC8(Moby *self) {
    Vars *vars = self->vars;
    Path *path = vars->track->path;
    s32 i;

    for (i = 0; i < path->count - 1; i++) {
        Moby *moby = func_0046B930(0x1A7B, 0);

        if (moby != 0) {
            vu0_q *point = &path->points[i];
            vu0_q *basis;
            vu0_q delta;
            f32 length, stretch;
            s32 last;

            moby->update_dist = 0;
            moby->f31 = 1;
            moby->draw_dist = 0x40;
            func_00476C38(moby);
            moby->flags |= 0x104;
            moby->position = point[0];
            delta = vu0_sub_xyz(point[1], point[0]);
            moby->angle[2] = func_004539F0(vec_x(delta), vec_y(delta));
            moby->angle[1] = -func_004539F0(length_xy(delta), vec_z(delta));
            euler_basis(moby, moby->angle);
            length = length_xyz(delta);
            last = path->count - 2;
            basis = moby->basis;
            if (i != last) {
                stretch = 1.0f / (length * 1.1f);
                moby->scale = moby->type->scale * length * 1.1f;
            } else {
                stretch = 1.0f / (length * 0.9f);
                moby->scale = moby->type->scale * length * 0.9f;
            }
            basis[1] = vu0_scale_xyz(basis[1], vu0_float_x(stretch));
            moby->flags |= 1;
            moby->f31 = 0;
            func_004706F0(moby);
        }
        vars->parts[i] = moby;
    }
}
