/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x24 - 0x14];
    f32 scale;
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
    u8 pad28[0x31 - 0x28];
    u8 drawn;
    u8 pad32[2];
    u16 mode;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    struct Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad0000[0x22F0];
    Moby *weapon_moby;
} Hero;

typedef struct Vars {
    u8 pad00[0x68];
    s32 target;
    Beam *beam;
    Moby *source;
    s32 joint;
    f32 strength;
    Moby *parts[9];
    vu0_q start;
    Hero *hero;
} Vars;

extern void effect_clear_owner(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern f32 math_atan2(f32, f32);
extern void sound_stop_moby_voices(Moby *, s32);
extern s32 sound_voice_is_active(s32, Moby *);
extern void sound_play_moby(s32, s32, Moby *);
extern void moby_update_bounds(Moby *);
extern void moby_set_rgb(Moby *, s32, s32, s32);
extern u8 *moby_array;

/* Sets the axes of a moby from its three angles. */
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

/* Returns the length of the x, y and z parts of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(root);
}

/* Returns the length of the x and y parts of a vector. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Gives a vector another fourth lane. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Stretches a beam from its source to its target: places the points of its strip and turns and scales a part along each
 * piece. A beam without strength is cleared and hidden. */
void beam_link_stretch_parts(Moby *moby) {
    Vars *vars = moby->vars;
    Strip *strip = vars->beam->strip;
    s32 i, j, k;

    if (vars->strength <= 0.0f) {
        qzero(&vars->beam->center);
        for (i = 0; i < strip->count; i++) {
            qzero(&strip[i + 1].point);
        }
        for (i = 0; i < strip->count - 1; i++) {
            Moby *part = vars->parts[i];

            part->collision = 0;
            part->alpha = 0;
            part->drawn = 0;
            part->mode |= 1;
        }
    } else {
        vu0_q start, end;
        f32 step;

        if (vars->source != 0) {
            if (vars->hero != 0) {
                Moby *held = vars->hero->weapon_moby;

                if (held != 0 && held->kind == 0x20F7) {
                    vars->source = held;
                } else {
                    effect_clear_owner(moby);
                }
            }
            if (vars->source != 0) {
                moby_joint_world_position(vars->source, vars->joint, &vars->start);
            }
        }
        start = vars->start;
        end = vector_lerp(start, ((Moby *)(moby_array + (vars->target << 8)))->position, vars->strength);
        step = 1.0f / (strip->count - 1);
        for (j = strip->count - 1; j >= 0; j--) {
            vu0_q point = vector_lerp(start, end, j * step);

            strip[j + 1].point = point;
            if (j < strip->count - 1) {
                set_w(&strip[j + 1].point, vu0_w_float(length_xyz(vu0_sub_xyz(strip[j + 2].point, point))));
            } else {
                set_w(&strip[j + 1].point, vu0_w_bits(0));
            }
        }
        for (k = 0; k < strip->count - 1; k++) {
            Moby *part = vars->parts[k];
            vu0_q *p = &strip[k + 1].point;

            if (part != 0) {
                vu0_q point, way;
                f32 length;
                vu0_q thin;

                if (moby->state == 4) {
                    sound_stop_moby_voices(part, 1);
                } else if (sound_voice_is_active(0, part) == 0) {
                    sound_play_moby(0, 4, part);
                }
                part->position = p[0];
                point = p[0];
                length = vec_w(point);
                way = vu0_sub_xyz(p[1], point);
                part->angle[2] = math_atan2(vec_x(way), vec_y(way));
                part->angle[1] = -math_atan2(length_xy(way), vec_z(way));
                thin = vu0_float_x(0.25f / length);
                euler_basis(part, part->angle);
                part->scale = part->class_data->scale * length;
                part->basis[1] = vu0_scale_xyz(part->basis[1], thin);
                part->basis[2] = vu0_scale_xyz(part->basis[2], thin);
                moby_update_bounds(part);
                moby_set_rgb(part, 0xFF, 0xFF, 0xFF);
                part->alpha = vars->strength * 255.0f;
                part->drawn = 1;
                part->mode &= ~1;
                part->collision = part->class_data->collision;
            }
        }
        vars->beam->center = vu0_scale_xyz(vu0_add_xyz(strip[1].point, strip[strip->count].point), vu0_const_x(0x3F000000));
        set_w(&vars->beam->center, vu0_w_float(length_xyz(vu0_sub_xyz(strip[1].point, strip[strip->count].point))));
    }
}
