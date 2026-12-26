/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x24 - 0x14];
    f32 scale;
    u8 pad28[0x44 - 0x28];
    u16 mode;
} MobyClass;

/* The first quadword holds the count, the points follow. */
typedef union {
    s32 count;
    vu0_q point;
} Strip;

typedef struct {
    vu0_q center;
    Strip *strip;
} Beam;

struct Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    MobyClass *class_data;
    u8 pad28[0x34 - 0x28];
    u16 mode;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Vars {
    u8 pad00[0x70];
    Beam *beam;
    u8 pad74[0x90 - 0x74];
    f32 progress;
    u8 pad94[4];
    Moby *parts[1];
} Vars;

extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 math_atan2(f32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void moby_update_bounds(Moby *);
extern void link_beam_get_start(Moby *, vu0_q *);
extern void link_beam_get_end(Moby *, vu0_q *);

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

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(root);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Gives a vector another fourth lane. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Stretches a beam between its two ends: places the points of its strip and turns and scales a part along each piece. */
void link_beam_stretch(Moby *moby) {
    Vars *vars = moby->vars;
    Strip *strip = vars->beam->strip;
    vu0_q start, end;
    s32 i;

    link_beam_get_start(moby, &start);
    link_beam_get_end(moby, &end);
    for (i = 0; i < strip->count; i++) {
        strip[i + 1].point = vector_lerp(start, end, (f32)i / (f32)(strip->count - 1));
        set_w(&strip[i + 1].point, vu0_w_bits(0));
    }
    for (i = 0; i < strip->count - 1; i++) {
        vu0_q *point_ref = &strip[i + 1].point;
        Moby *part;

        set_w(&point_ref[0], vu0_w_float(length_xyz(vu0_sub_xyz(point_ref[0], point_ref[1]))));
        part = vars->parts[i];
        if (part != 0) {
            vu0_q point, way;
            f32 length;

            part->position = point_ref[0];
            point = point_ref[0];
            length = vec_w(point);
            way = vu0_sub_xyz(point_ref[1], point);
            if (length < 0.01f || vars->progress < 0.01f) {
                part->collision = 0;
                part->mode = (part->mode | 0x41) & 0xEFFF;
                sound_stop_moby_voices(part, 1);
            } else {
                part->mode &= ~0x41;
                part->mode |= part->class_data->mode & 0x1000;
                part->collision = part->class_data->collision;
            }
            part->angle[2] = math_atan2(vec_x(way), vec_y(way));
            part->angle[1] = -math_atan2(length_xy(way), vec_z(way));
            euler_basis(part, part->angle);
            part->scale = part->class_data->scale * length;
            part->basis[1] = vu0_scale_xyz(part->basis[1], vu0_float_x(0.5f / length));
            moby_update_bounds(part);
            part->f67 = moby->state;
            part->alpha = vars->progress * 255.0f;
        }
    }
    vars->beam->center = vu0_add_xyz(strip[1].point, strip[strip->count].point);
    vars->beam->center = vu0_scale_xyz(vars->beam->center, vu0_const_x(0x3F000000));
    set_w(&vars->beam->center, vu0_w_float(length_xyz(vu0_sub_xyz(strip[1].point, strip[strip->count].point)) * 0.5f));
}
