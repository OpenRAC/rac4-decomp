/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 blast_timer_ticks;
extern void draw_mirrored_screen_overlay(u8 *, s32, s32, f32, f32, f32, f32);

/* Forward the object's state block with the fixed drawing parameters. */
void eruptor_warp(u8 *state)
{
    draw_mirrored_screen_overlay(state + 0x10, 0x42, blast_timer_ticks * 5, 1.0f, 0.0f, 0.0f, 0.9f);
}
