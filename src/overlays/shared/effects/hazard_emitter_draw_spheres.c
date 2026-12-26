/* cflags: -mno-split-addresses -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x110];
    vu0_q position;
    u8 pad120[0x1E0 - 0x120];
    f32 angle_a[4];
    f32 angle_b[4];
    u8 pad200[0x58C - 0x200];
    f32 scale;
    u32 color;
    u8 pad594[4];
    f32 alpha;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern u8 draw_camera[];
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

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
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}


/* Draws an object's effect twice at its place, once in each of its two turns: a sphere scaled by
   the radius in the pvars, skipped when it is near zero. */
void hazard_emitter_draw_spheres(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q position = vars->position;

    {
        vu0_q rows[4];
        vu0_q *m = rows;

        euler_basis(rows, vars->angle_a);
        vu0_store_axis(&rows[3]);
        rows[0] = vu0_scale_xyz(rows[0], vu0_load_x(vars->scale));
        rows[1] = vu0_scale_xyz(rows[1], vu0_load_x(vars->scale));
        rows[2] = vu0_scale_xyz(rows[2], vu0_load_x(vars->scale));
        rows[3] = position;
        if (vars->alpha > 0.0001f) {
            draw_sphere(draw_camera, m, 0xD, 1.0f, vars->color, 0xA, 1, 1.0f, -4.0f);
        }
    }
    {
        vu0_q rows[4];
        vu0_q *m = rows;

        euler_basis(rows, vars->angle_b);
        vu0_store_axis(&rows[3]);
        rows[0] = vu0_scale_xyz(rows[0], vu0_load_x(vars->scale));
        rows[1] = vu0_scale_xyz(rows[1], vu0_load_x(vars->scale));
        rows[2] = vu0_scale_xyz(rows[2], vu0_load_x(vars->scale));
        rows[3] = position;
        if (vars->alpha > 0.0001f) {
            draw_sphere(draw_camera, m, 0xD, 1.0f, vars->color, 0xA, 1, 1.0f, -4.0f);
        }
    }
}
