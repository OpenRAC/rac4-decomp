#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
extern s32 screen_upscale_list_size;
extern u32 *display_list_cursor;
extern u8 blur_overlay_downsample_list[];
extern s32 vu1_data_offset, screen_upscale_data_size, blur_pong_buffer;
s32 screen_blur_overlay_alpha = 128;
s32 texture_vram_reserved_size = 0;
extern void screen_draw_buffer_overlay(s32, s32, s32, s32, s32, s32, u32, u32);
/* Appends a fixed packet and then draws a 256x256 effect buffer over the screen. */
void screen_effects_draw_blur_overlay(void)
{
    display_list_cursor[0] = (screen_upscale_list_size >> 4) | 0x30000000;
    display_list_cursor[1] = (u32)blur_overlay_downsample_list;
    display_list_cursor[2] = vu1_data_offset | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    vu1_data_offset += screen_upscale_data_size;
    display_list_cursor += 4;
    screen_draw_buffer_overlay(blur_pong_buffer, 256, 256, 1, 0, screen_blur_overlay_alpha, 0x00808080, 0x00ffffff);
    texture_vram_reserved_size = 0;
}
