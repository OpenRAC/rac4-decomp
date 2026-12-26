/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *moby_spawn_pal(s32, s32);
extern f32 rand_angle_pal(void);

f32 dome_blast_scale = 0.25f;
s32 D_L01_002218D4 = 0;
s32 dome_blast_sphere_radius = 0;
f32 dome_blast_dome_scale_y = 3.0f;
f32 dome_blast_dome_scale_x = 1.0f;
s32 dome_blast_warp_duration_frames = 0xF;
extern s32 D_L01_00223D10;
extern f32 dome_blast_top_band_angle;
extern f32 dome_blast_upper_band_angle;
extern f32 dome_blast_equator_band_angle;
extern f32 dome_blast_lower_band_angle;
extern f32 dome_blast_bottom_band_angle;
extern f32 dome_blast_middle_band_angle;
extern f32 dome_blast_third_band_angle;
extern f32 dome_blast_fourth_band_angle;
extern f32 dome_blast_fifth_band_angle;
extern f32 dome_blast_sixth_band_angle;
extern f32 dome_blast_seventh_band_angle;
extern f32 dome_blast_eighth_band_angle;

u8 *dome_blast_spawn(u128 *pos, u128 *vel, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag) STACK_ARGS;

/* Spawns a blast moby (class 0x2457) at a position with velocity, color and size, resets the
   blast globals and picks 12 random angles; most other arguments are not read. Returns the moby
   or 0. */
u8 *dome_blast_spawn(u128 *position, u128 *velocity, u128 *color, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                      f32 f0, f32 f1, f32 f2, f32 f3, f32 size, s32 s0, s32 s1, u8 flag)
{
    u8 *moby;
    u8 *pvars;

    moby = moby_spawn_pal(0x2457, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0xAC);
        *(u128 *)(moby + 0x10) = *position;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        *(u8 *)(moby + 0x20) = 0;
        *(s32 *)(pvars + 0x24) = 0x57;
        *(f32 *)(pvars + 0x28) = 2.0f;
        *(s32 *)(pvars + 0x2C) = 0x19;
        *(s32 *)(pvars + 0x20) = 0;
        D_L01_002218D4 = 0;
        dome_blast_sphere_radius = 0;
        *(s16 *)(pvars + 0x3E) = 0x50;
        *(f32 *)(pvars + 0x30) = 1.0f;
        dome_blast_scale = 0.25f;
        *(u128 *)(pvars + 0x10) = *velocity;
        *(s16 *)(pvars + 0x3C) = 0x11;
        dome_blast_dome_scale_y = 1.0f;
        dome_blast_dome_scale_x = 1.0f;
        *(u128 *)pvars = *color;
        D_L01_00223D10 = (dome_blast_warp_duration_frames * 5 + 2) / 6;
        *(s32 *)(pvars + 0x34) = -1;
        *(f32 *)(pvars + 0x38) = size;
        *(u8 *)(moby + 0x67) = flag;
        dome_blast_top_band_angle = rand_angle_pal();
        dome_blast_upper_band_angle = rand_angle_pal();
        dome_blast_equator_band_angle = rand_angle_pal();
        dome_blast_lower_band_angle = rand_angle_pal();
        dome_blast_bottom_band_angle = rand_angle_pal();
        dome_blast_middle_band_angle = rand_angle_pal();
        dome_blast_third_band_angle = rand_angle_pal();
        dome_blast_fourth_band_angle = rand_angle_pal();
        dome_blast_fifth_band_angle = rand_angle_pal();
        dome_blast_sixth_band_angle = rand_angle_pal();
        dome_blast_seventh_band_angle = rand_angle_pal();
        dome_blast_eighth_band_angle = rand_angle_pal();
    }
    return moby;
}
