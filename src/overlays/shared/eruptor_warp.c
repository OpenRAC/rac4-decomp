#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/shared/Type1.c (func_L01_0038CDC8). */
typedef struct {
    u8 pad_0[0x10];
    u8 position[0x10];
} Moby;

/* The warp's timer, set at the spawn from the last burst's 30 less its distance from the camera,
   kept within 15 to 30 (0x1E1F9C on NTSC-U) */
extern s32 blast_timer_ticks;
extern void draw_mirrored_screen_overlay(void *position, s32 texture, s32 alpha, f32 a, f32 b, f32 c, f32 d);

/* eruptor_warp: the screen warp while its timer runs, as the Shock Cannon's: texture 66 at
   5 x the timer; the four floats (1, 0, 0, 0.9) aren't read */
void eruptor_warp(Moby *blast) {
    draw_mirrored_screen_overlay(blast->position, 0x42, blast_timer_ticks * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
