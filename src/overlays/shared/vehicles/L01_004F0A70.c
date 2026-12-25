/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0x8C];
    u8 *sprite;
} ParticleTable;

typedef struct {
    u8 pad00[0x2C8];
    s32 f2C8;
} VehicleState;

typedef struct {
    u8 pad00[8];
    VehicleState *(*get)(void *);
} VehicleOps;

typedef struct {
    u8 pad00[0x4C];
    VehicleOps *ops;
} VehicleVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x12];
    s16 radius;
    u8 pad34[0x78];
    VehicleVars *vars;
    u8 padB0[8];
    void *target;
} VehicleMoby;

extern ParticleTable D_00298958;
extern s32 draw_camera;
extern s32 func_00452D98(s32 *, vu0_q *, f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q func_00477B90(f32);
extern void func_00414EC8(vu0_q *, s32, s32, f32, f32);
extern void particle_spawn_drifting_puff(vu0_q *, f32 *, s32, f32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* Spawns rings, ripples and flying droplets around a point offset from a vehicle that is in view. */
void func_L01_004F0A70(VehicleMoby *moby, vu0_q *offset, s32 ripples, s32 droplets, s32 rings) {
    f32 heading[2];
    vu0_q position;
    vu0_q velocity;
    vu0_q pair;
    f32 scale;
    s32 i;
    s32 vf15;
    s32 j;
    s32 k;
    u32 side;
    f32 angle;
    f32 speed;
    f32 up;
    f32 spread;
    f32 x;
    f32 y;
    u8 *particle;

    if (func_00452D98(&draw_camera, &moby->position, moby->radius, 5.0f) == -1) {
        return;
    }
    scale = lerp_float(3.0f, 7.0f, (moby->vars->ops->get(moby->target)->f2C8 - 0x78) / 60.0f);
    for (i = 0; i < rings; i++) {
        {
            vu0_q at = moby->position;
            position = vu0_add_xyz(*offset, at);
        }
        func_00414EC8(&position, 3, 0, rand_range(scale * 0.75f, scale * 1.25f), 1.025f);
    }
    for (j = 0; j < ripples; j++) {
        position = vu0_add_xyz(moby->position, *offset);
        pair = func_00477B90(0.3f);
        position = vu0_add_xy(position, pair);
        particle_spawn_drifting_puff(&position, (f32 *)offset + 2, -1, rand_range(0.3f, 0.6f) * scale * 0.5f, 5250.0f);
    }
    for (k = 0; k < droplets; k++) {
        vu0_q *vp = &velocity;
        vu0_q *pp = &position;
        angle = rand_angle();
        speed = rand_range(0.033333335f, 0.083333336f);
        vu0_sin_cos(angle, heading, vf15);
        x = heading[0] * speed;
        y = heading[1] * speed;
        up = rand_range(0.06666667f, 0.11666667461395264f);
        velocity = vu0_join(vu0_xy_floats(y, x), vu0_z_float(up));
        spread = vec_x(velocity) * 8.0f;
        up = -rand_range(0.0f, 0.2f);
        pair = vu0_join(vu0_quad_floats(spread, spread), vu0_z_float(up));
        position = vu0_add_xyz(moby->position, pair);
        particle = func_00494FC8(pp, vp, rand_int(0x3C, 0x78), 2, 0x80808080, 0x808080, 0,
                                 0.3f * 210000.0f, rand_range(0.3f * 0.5f, 0.3f) * 210000.0f, 10.0f);
        if (particle != 0) {
            particle[3] = 0x44;
            particle[2] = *D_00298958.sprite;
        }
    }
}
