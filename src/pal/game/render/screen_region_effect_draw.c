#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    char pad[0x18];
    s32 screen_width;
    s32 screen_height;
    char pad20[0xC];
    s32 f2C;
    s32 f30;
    s32 region_left;
    s32 region_top;
    s32 region_right;
    s32 region_bottom;
} ScreenEffectsConfig;

typedef struct {
    char pad[0x10];
    s32 f10;
    s32 f14;
} Bounds;

extern s32 screen_region_blur_list_size[1];
extern char *display_list_cursor;
extern char screen_region_blur_packet[];
extern char screen_region_clut_buffers[];
extern s32 screen_region_clut_address[1];
extern s32 screen_effect_source_address[1];
extern s32 screen_capture_buffer_256[1];
extern ScreenEffectsConfig screen_effects_config;
extern Bounds screen_info;
extern void screen_region_capture_256(void);
extern void screen_strip_shift_pass(void);
extern void gs_palette_upload_add(s32, s32);
extern void draw_indexed_rect_add(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void screen_draw_buffer_overlay(s32, s32, s32, s32, s32, s32, s32, s32);
extern void gs_add_register_write(s32, u64, s32);

s32 inverse_alpha_palette_index = 0;
u8 screen_region_overlay_sprite_enabled = 0;

/* Draws the screen region effect: captures the region, runs the shift and palette passes and
   draws the result back, with an optional sprite over the region. */
void screen_region_effect_draw(void)
{
    s32 x;
    s32 y;
    u64 mask;
    u64 value;

    screen_region_capture_256();
    *(s32 *)(display_list_cursor + 0) = (screen_region_blur_list_size[0] >> 4) | 0x30000000;
    *(s32 *)(display_list_cursor + 4) = (s32)screen_region_blur_packet;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = (screen_region_blur_list_size[0] >> 4) | 0x50000000;
    display_list_cursor += 16;
    screen_strip_shift_pass();
    gs_palette_upload_add(screen_region_clut_address[0], (s32)screen_region_clut_buffers + (inverse_alpha_palette_index << 10));
    draw_indexed_rect_add(screen_effect_source_address[0], screen_effects_config.screen_width, screen_effects_config.screen_height,
                  screen_effects_config.region_left << 4, screen_effects_config.region_top << 4,
                  screen_effects_config.region_right << 4, screen_effects_config.region_bottom << 4, 0xFFFF,
                  screen_region_clut_address[0]);
    screen_draw_buffer_overlay(screen_capture_buffer_256[0], 0x100, 0x100, 0, 1, 0x80, 0x00808080, 0xFFFF);
    if (screen_region_overlay_sprite_enabled) {
        mask = 0xFFFF00000000ULL;
        gs_add_register_write(0x47, 0x70000, 0);
        gs_add_register_write(1, 0x3F80000080808080ULL, 0);
        gs_add_register_write(0x42, 0x8000000098ULL, 0);
        gs_add_register_write(0x42, 0x8000000098ULL, 0);
        gs_add_register_write(0, 0x146, 0);

        y = (screen_effects_config.f2C << 4) + screen_info.f10 - 8;
        x = (screen_effects_config.f30 << 4) + screen_info.f14 - 8;
        value = screen_info.f10 - 8;
        value |= (u64)(screen_info.f14 - 8) << 16;
        value |= mask;
        gs_add_register_write(5, value, 0);
        value = ((u64)(s64)x << 16) | y | mask;
        gs_add_register_write(5, value, 0);
    }
}
