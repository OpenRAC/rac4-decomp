/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn_pal(s32, s32);
extern f32 rand_angle_pal(void);

f32 blast_ring_scale = 1.0f;
s32 D_L01_00221194 = 0;
s32 blast_ball_radius = 0;
f32 blast_dome_scale_y = 3.0f;
f32 blast_dome_scale_x = 1.0f;
s32 blast_warp_duration_frames = 0xF;
extern s32 blast_timer_ticks;
extern f32 D_L01_00223C50;
extern f32 D_L01_00223C54;
extern f32 D_L01_00223C58;
extern f32 D_L01_00223C5C;
extern f32 D_L01_00223C60;
extern f32 D_L01_00223C64;
extern f32 blast_top_arc_angle;
extern f32 blast_upper_arc_angle;
extern f32 blast_equator_arc_angle;
extern f32 blast_lower_arc_angle;
extern f32 blast_bottom_arc_angle;
extern f32 blast_middle_arc_angle;

u8 *blast_effect_spawn(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1) STACK_ARGS;

/* Spawns an effect object with its position, velocity and colour and seeds its random table; the other arguments are not read. Returns the object, or 0. */
u8 *blast_effect_spawn(u128 *pos, u128 *vel, u128 *color, f32 f0, f32 f1, f32 f2, f32 f3, s32 a3, s32 a4, s32 a5, s32 a6,
                      s32 a7, s32 s0, s32 s1)
{
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn_pal(0x1888, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *pos;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x57;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x19;
        *(s32 *)(pvars + 0x20) = 0;
        D_L01_00221194 = 0;
        blast_ball_radius = 0;
        *(s32 *)(pvars + 0x30) = 0x50;
        *(f32 *)(pvars + 0x34) = 1.0f;
        blast_ring_scale = 1.0f;
        *(u128 *)(pvars + 0x10) = *vel;
        *(s32 *)(pvars + 0x3C) = 0x11;
        blast_dome_scale_y = 1.0f;
        blast_dome_scale_x = 1.0f;
        *(u128 *)pvars = *color;
        blast_timer_ticks = (blast_warp_duration_frames * 5 + 2) / 6;
        *(s32 *)(pvars + 0x38) = -1;
        D_L01_00223C50 = rand_angle_pal();
        D_L01_00223C54 = rand_angle_pal();
        D_L01_00223C58 = rand_angle_pal();
        D_L01_00223C5C = rand_angle_pal();
        D_L01_00223C60 = rand_angle_pal();
        D_L01_00223C64 = rand_angle_pal();
        blast_top_arc_angle = rand_angle_pal();
        blast_upper_arc_angle = rand_angle_pal();
        blast_equator_arc_angle = rand_angle_pal();
        blast_lower_arc_angle = rand_angle_pal();
        blast_bottom_arc_angle = rand_angle_pal();
        blast_middle_arc_angle = rand_angle_pal();
    }
    return moby;
}
