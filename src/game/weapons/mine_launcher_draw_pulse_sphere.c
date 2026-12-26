/* cflags: -mno-split-addresses -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xA0];
    vu0_q fC0[3];
} PulseSphereOwnerMoby;

typedef struct {
    PulseSphereOwnerMoby *owner;
    u8 pad4[0x14];
    f32 pulse_angle;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern s32 D_00221288[];
extern f32 angle_wrap_floor(f32);
extern f32 math_sin(f32);
extern void draw_sphere(void *, vu0_q *, s32, f32, u32, s32, s32, f32, f32);

/* Draws a ring that pulses in size and brightness around the owner. */
void mine_launcher_draw_pulse_sphere(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q m[4];
    f32 wave;
    vu0_q size;
    f32 level;
    f32 scale;
    u32 color;

    vars->pulse_angle += 0.08f;
    wave = math_sin(angle_wrap_floor(vars->pulse_angle));
    scale = 0.65f;
    level = 20.0f;
    scale = wave * 0.055f + scale;
    size = vu0_float_x(scale);
    m[0] = vu0_scale_xyz(vars->owner->fC0[0], size);
    m[1] = vu0_scale_xyz(vars->owner->fC0[1], size);
    m[2] = vu0_scale_xyz(vars->owner->fC0[2], size);
    m[3] = vars->owner->f10;
    level = 40.0f - wave * level;
    color = ((0x7F - (s32)level) << 24) | 0x804080;
    level = 80.0f - wave * 40.0f;
    color = (0x80 - (s32)level) | (color & 0xFFFFFF00);
    draw_sphere(D_00221288, m, 0x25, 1.0f, color, 0xA, 0, 0.75f, -2.0f);
}
