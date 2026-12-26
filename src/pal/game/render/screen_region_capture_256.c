/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x34];
    s32 region_left;
    s32 region_top;
    s32 region_right;
    s32 region_bottom;
    f32 scale_x;
    f32 scale_y;
} ScreenEffectsConfig;

extern ScreenEffectsConfig screen_effects_config;
extern u8 *display_list_cursor;
extern s32 screen_effect_width;
extern s32 screen_effect_height;
extern s32 screen_capture_buffer_256;
extern s32 screen_region_source_address;
extern void gif_draw_texture_to_target(PalCommandCursor *, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Draws the effect's part of the screen, scaled and offset, into a 256x256 buffer. */
void screen_region_capture_256(void)
{
    PalCommandCursor cursor;
    u8 *start = display_list_cursor + 0x10;
    s32 x0 = screen_effects_config.region_left << 4;
    s32 y0 = screen_effects_config.region_top << 4;
    s32 x1 = screen_effects_config.region_right << 4;
    s32 y1 = screen_effects_config.region_bottom << 4;
    s32 offset_u = ((s32)(screen_effects_config.scale_x * 256.0f) << 4) - 8;
    s32 offset_v = ((s32)(screen_effects_config.scale_y * 256.0f) << 4) - 8;
    s32 log_w;
    s32 log_h;
    u32 qword_count;

    cursor.pairs = (u64 *)start;
    *cursor.pairs++ = 0x1000000000000005ULL;
    *cursor.pairs++ = 0xE;
    *cursor.pairs++ = 0;
    *cursor.pairs++ = 0x3F;
    *cursor.pairs++ = 0xA0000000A0ULL;
    *cursor.pairs++ = 0x19;
    *cursor.pairs++ = 0x100000000ULL;
    *cursor.pairs++ = 0x4F;
    *cursor.pairs++ = 0x60;
    *cursor.pairs++ = 0x15;
    *cursor.pairs++ = 5;
    *cursor.pairs++ = 9;
    if (screen_effect_width & (screen_effect_width - 1)) {
        log_w = 31 - plzcw_asm(screen_effect_width);
    } else {
        log_w = 30 - plzcw_asm(screen_effect_width);
    }
    if (screen_effect_height & (screen_effect_height - 1)) {
        log_h = 31 - plzcw_asm(screen_effect_height);
    } else {
        log_h = 30 - plzcw_asm(screen_effect_height);
    }
    gif_draw_texture_to_target(&cursor, screen_region_source_address, screen_effect_width, screen_effect_height, screen_effect_width >> 6,
                  log_w, log_h, screen_capture_buffer_256, 256, 256, 4, 0x98, 0x98, offset_u + 0xA0, offset_v + 0xA0,
                  x0, y0, x1, y1);
    qword_count = (u32)((u8 *)cursor.pairs - start) >> 4;
    ((u32 *)display_list_cursor)[0] = qword_count | 0x10000000;
    ((u32 *)display_list_cursor)[1] = 0;
    ((u32 *)display_list_cursor)[2] = 0;
    ((u32 *)display_list_cursor)[3] = qword_count | 0x50000000;
    display_list_cursor += (qword_count << 4) + 0x10;
}
