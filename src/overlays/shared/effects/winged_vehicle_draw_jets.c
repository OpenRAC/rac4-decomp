/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1F4];
    f32 f1F4;
    f32 brightness;
    f32 glow;
    u8 pad200[0x2];
    u8 f202;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x11];
    s16 f32;
    u8 pad34[0x78];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    f32 u;
    f32 v;
} Uv;

extern vu0_q D_003A5F10[4];
extern vu0_q D_003A5F50[4];
vu0_q *winged_vehicle_jet_points_pointer[1] = { D_003A5F10 };
vu0_q *D_00222164[1] = { D_003A5F50 };
extern vu0_q *quad_corners[2];
extern u32 *quad_colors[2];
extern Uv *quad_uvs[2];
extern s32 draw_camera[2];
typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} Player;
extern Player camera_eye_position[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern u32 color_mix(u32, u32, f32);
extern f32 rand_range(f32, f32);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vec_x(sum);
}

static __inline__ void put(s32 n, u32 color) {
    quad_colors[0][n] = color;
    quad_uvs[0][n].u = 0.0f;
    quad_uvs[0][n].v = 0.0f;
}

static __inline__ void repeat(s32 n, s32 from) {
    quad_colors[0][n] = quad_colors[0][from];
    quad_uvs[0][n].u = quad_uvs[0][from].u;
    quad_uvs[0][n].v = quad_uvs[0][from].v;
    quad_corners[0][n] = quad_corners[0][from];
}

/* How bright the wing is at the moment. */
static __inline__ f32 light_of(Vars *vars) {
    if (vars->f1F4 < 0.0f && vars->glow < -vars->f1F4) {
        return -vars->f1F4;
    }
    if (vars->f1F4 > 0.0f) {
        return vars->f1F4;
    }
    return vars->glow;
}

/* Draws a small wing on both sides of a moby: its middle in a colour that depends on the angle it is seen from, and
   a rim that fades to black and flickers. The brightness is worked out for the rim, but nothing uses it. */
void winged_vehicle_draw_jets(Moby *moby) {
    vu0_q mirror[3];
    vu0_q ahead;
    Vars *vars;
    u32 rim_color, body_color;
    f32 facing, glow;
    s32 n, i;

    if (moby->pvars == 0) {
        return;
    }
    if (effect_sphere_is_visible(draw_camera, &moby->position, moby->f32, 2.25f) == -1) {
        return;
    }
    vars = moby->pvars;
    if (vars->f202 != 0) {
        return;
    }
    mirror[0] = moby->basis[0];
    mirror[1] = moby->basis[1];
    mirror[2] = moby->basis[2];
    mirror[1] = vu0_neg_xyz(mirror[1]);
    ahead = vu0_sub_xyz(moby->position, camera_eye_position[0].f0);
    vu0_normalize(&ahead);
    facing = dot(moby->basis[0], ahead);
    facing = fmax_asm(facing, 0.0f);
    glow = vars->glow;
    if (moby->state == 3) {
        rim_color = color_mix(0xFF000000, 0xFF081018, vars->brightness);
        body_color = color_mix(rim_color, color_mix(0xFF000000, 0xFF0C141C, vars->brightness), facing);
    } else if (vars->f1F4 >= 0.0f) {
        rim_color = color_mix(0xFF081018, 0xFF102030, vars->f1F4 * 0.5f);
        body_color = color_mix(rim_color, color_mix(0xFF0C141C, 0xFF304050, vars->f1F4 * 0.5f), facing);
    } else {
        rim_color = color_mix(0xFF081018, 0xFF102030, glow);
        body_color = color_mix(rim_color, color_mix(0xFF0C141C, 0xFF304050, glow), facing);
    }
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    gs_set_texture(quad_corners, 0x16);
    if (facing > 0.0f) {
        n = 0;
        for (i = 0; i < 4; i++) {
            put(n, body_color);
            quad_corners[0][n] = vu0_turn_onto(winged_vehicle_jet_points_pointer[0][i], moby->basis, moby->position);
            n++;
            put(n, body_color);
            quad_corners[0][n] = vu0_turn_onto(winged_vehicle_jet_points_pointer[0][i], mirror, moby->position);
            n++;
        }
        draw_buffers_submit(quad_corners, n, 1, 1);
    }
    if (glow > 0.0f) {
        f32 length = glow * 0.75f * rand_range(0.9f, 1.1f);
        /* FAKEMATCH: this store is dead, n is set again below. The disc works the brightness out and compares it, with no branch behind it. */
        if (light_of(vars)) {
            n = 0;
        }

        n = 0;
        for (i = 0; i < 4; i++) {
            put(n, rim_color);
            quad_corners[0][n] = vu0_turn_onto(winged_vehicle_jet_points_pointer[0][i], moby->basis, moby->position);
            n++;
            put(n, 0x80000000);
            quad_corners[0][n] = vu0_turn_onto(D_00222164[0][i], moby->basis, moby->position);
            quad_corners[0][n] = vu0_sub_xyz(quad_corners[0][n], vu0_scale_xyz(moby->basis[0], vu0_float_x(length)));
            n++;
        }
        for (i = 3; i >= 0; i--) {
            put(n, rim_color);
            quad_corners[0][n] = vu0_turn_onto(winged_vehicle_jet_points_pointer[0][i], mirror, moby->position);
            n++;
            put(n, 0x80000000);
            quad_corners[0][n] = vu0_turn_onto(D_00222164[0][i], mirror, moby->position);
            quad_corners[0][n] = vu0_sub_xyz(quad_corners[0][n], vu0_scale_xyz(moby->basis[0], vu0_float_x(length)));
            n++;
        }
        repeat(n, 0);
        n++;
        repeat(n, 1);
        n++;
        draw_buffers_submit(quad_corners, n, 1, 1);
    }
}
