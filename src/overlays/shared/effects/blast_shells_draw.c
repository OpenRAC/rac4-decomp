/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0000[0x26E4];
    u8 *stats;
} Player;

typedef struct {
    u8 pad00[0x40];
    Player *player;
    u8 pad44[4];
    s32 light;
    u8 level;
    u8 pad4D[2];
    u8 slot;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x6A - 0x20];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
} Moby;

typedef struct {
    vu0_q color;
    vu0_q position;
} Light;

extern s32 draw_camera;
extern Light dynamic_lights[];

extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);
extern s32 alpha_mod_installed_count(u8 *, s32, s32);

/* A vector from three numbers with w zero. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Builds a rotation matrix from three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60_vf(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60_vf(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60_vf(angle[2], vf15);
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

/* Stores three angles with a zero fourth word. */
static __inline__ void set_angles(f32 *angle, f32 x, f32 y, f32 z) {
    angle[0] = x;
    angle[1] = y;
    angle[2] = z;
    ((s32 *)angle)[3] = 0;
}

/* Copies three axes. */
static __inline__ void copy_basis(vu0_q *m, const vu0_q *basis) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
}

/* Draws the two shells of a blast that grows and fades, and gives its light the colour of the moment. */
void blast_shells_draw(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars != 0) {
        f32 t = (moby->timer * 2) / 30.0f;

        if (t <= 1.0f) {
            vu0_q m[4];
            vu0_q angle[1];
            f32 range = 12.0f;
            f32 fade;
            f32 radius;
            s32 alpha;
            s32 extra = alpha_mod_installed_count(vars->player->stats, vars->slot, 5);
            u32 color;

            if (extra > 0) {
                range += extra;
            }
            fade = 1.0f - t;
            alpha = fade * 255.0f;
            radius = range * t;
            if (vars->level == 0) {
                radius *= 0.5f;
            }
            color = alpha << 24 | 0x804020;
            {
                vu0_q size = vu0_float_x(radius);

                copy_basis(m, moby->basis);
                m[3] = vu0_unit_r();
                m[0] = vu0_scale_xyz(m[0], size);
                m[1] = vu0_scale_xyz(m[1], size);
                m[2] = vu0_scale_xyz(m[2], size);
                m[3] = moby->position;
                draw_sphere(&draw_camera, m, 47, t, color, 10, 0, 0.3f, 2.0f);
            }
            {
                vu0_q size;

                set_angles((f32 *)angle, 1.0f, -1.0f, 1.0f);
                euler_basis(m, (f32 *)angle);
                m[3] = vu0_unit_r();
                size = vu0_float_x(radius * 0.75f);
                m[0] = vu0_scale_xyz(m[0], size);
                m[1] = vu0_scale_xyz(m[1], size);
                m[2] = vu0_scale_xyz(m[2], size);
                m[3] = moby->position;
                draw_sphere(&draw_camera, m, 48, fade, color, 10, 0, 0.3f, 2.0f);
            }
            if (vars->light >= 0) {
                dynamic_lights[vars->light].color = vu0_set_x(dynamic_lights[vars->light].color, vu0_float_x(0.25f - t));
                dynamic_lights[vars->light].color = vu0_set_y(dynamic_lights[vars->light].color, vu0_float_x(0.5f - t));
                dynamic_lights[vars->light].color = vu0_set_z(dynamic_lights[vars->light].color, vu0_float_x(fade));
                dynamic_lights[vars->light].color = vu0_set_w(dynamic_lights[vars->light].color, vu0_w_float(fade));
            }
        }
    }
}
