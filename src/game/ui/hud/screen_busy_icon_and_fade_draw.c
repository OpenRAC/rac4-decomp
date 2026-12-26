#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct State {
    u8 p0[0x1C4];
    s32 screen;
    s32 p1C8;
    s32 menu;
} State;
extern State memcard_state;
extern s32 busy_icon_linger_frames, level_change_destination, frame_counter;
f32 screen_fade_amount = 0.0f;
extern void texture_uploads_frame_begin(s32);
extern void gs_add_register_write(s32, u64, u64);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_sprite(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);
extern void gfx_draw_rotated_sprite(s32, s32, u64, f32, f32, f32, f32, f32);
extern void dma_close_draw_section(void);
extern void screen_fill_color(s32, s32, s32, s32);
/* Draws the overlay over the screen: a busy icon with a turning part while a particular screen
   or menu is up, and for 30 frames after, then a black rectangle at the current fade amount. */
void screen_busy_icon_and_fade_draw(void)
{
    s32 spin_period;
    f32 angle;
    f32 size;
    if ((u32)memcard_state.screen - 15U <= 1U || memcard_state.menu == 15 || (busy_icon_linger_frames != 0 && level_change_destination >= 0)) {
        texture_uploads_frame_begin(1);
        spin_period = 55;
        size = 272.0f;
        gs_add_register_write(0x42, 0x8000000044UL, 0);
        gs_add_register_write(0x47, 0x3004B, 0);
        gfx_draw_sprite(425, 250, 64, 64, 0, 0, 64, 64, 0x80808080UL, texture_cache_get_tex0(3, 1));
        angle = (f32)(frame_counter % spin_period) * -6.2831854820251465f / (f32)spin_period;
        gfx_draw_rotated_sprite(64, 64, texture_cache_get_tex0(4, 1), 7312.0f, 4512.0f, size, size, angle);
        dma_close_draw_section();
        if ((u32)memcard_state.screen - 15U <= 1U || memcard_state.menu == 15)
            busy_icon_linger_frames = 30;
        else
            busy_icon_linger_frames = (s32)((u32)busy_icon_linger_frames - 1U);
    }
    gs_add_register_write(0x42, 0x8000000044UL, 0);
    screen_fill_color(0, 0, 0, (s32)(screen_fade_amount * 128.0f));
}
