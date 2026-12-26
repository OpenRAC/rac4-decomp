#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void gs_set_register_cached(void *, s32, u64, s32);
extern s32 D_00221270;
extern u64 screen_fill_gif_packet[];
extern s32 screen_info[];
extern s32 vram_layout[];
extern s16 display_settings[];
extern s32 display_list_cursor;

/* Pixel to drawing coordinate, 1/16 pixel with the origin at 0x8000. */
static inline s32 to_gs(s32 v)
{
    return (v << 4) + 0x8000;
}

/* Fill the drawing window with one colour: a ready-made packet for the full screen, else strips 32 pixels wide. */
void screen_fill_color(s32 red, s32 green, s32 blue, s32 alpha)
{
    gs_set_register_cached(&D_00221270, 0x4E, (0x31000000 | (vram_layout[2] >> 13)) | 0x100000000ULL, 0);
    gs_set_register_cached(&D_00221270, 1, (u64)red | ((u64)green << 8) | ((u64)blue << 16) | ((u64)alpha << 24), 0);
    if (screen_info[0] == display_settings[0xA8] && screen_info[1] == display_settings[0xA9]) {
        *(s32 *)display_list_cursor = 0x30000014;
        *(s32 *)(display_list_cursor + 4) = (s32)screen_fill_gif_packet;
        *(s32 *)(display_list_cursor + 8) = 0;
        *(s32 *)(display_list_cursor + 0xC) = 0x50000014;
        display_list_cursor += 0x10;
    } else {
        u64 *q = (u64 *)display_list_cursor;
        u64 *out;
        s32 strips, x, y, top, bottom, i, words;

        q[2] = 0x10A3400000000001ULL;
        q[3] = 0xE;
        q[4] = 0x30000;
        q[5] = 0x47;
        strips = screen_info[0] >> 5;
        q[6] = (u64)(strips | 0x8000) | 0x2400000000000000ULL;
        q[7] = 0x55;
        x = to_gs(screen_info[2]) - (display_settings[0xA8] << 3) - (screen_info[0] << 3);
        y = to_gs(screen_info[3]) - (display_settings[0xA9] << 3);
        top = y - (screen_info[1] << 3);
        bottom = y + (screen_info[1] << 3);
        out = q + 8;
        i = 0;
        if (i < strips) {
            do {
                *out++ = (x + i * 0x200) | ((u64)top << 16);
                *out++ = (x + i * 0x200 + 0x200) | ((u64)bottom << 16);
                i++;
            } while (i < strips);
        }
        words = (((s32)out - display_list_cursor) >> 4) - 1;
        *(s32 *)display_list_cursor = words | 0x10000000;
        *(s32 *)(display_list_cursor + 8) = 0;
        *(s32 *)(display_list_cursor + 0xC) = words | 0x50000000;
        display_list_cursor = (s32)out;
    }
    gs_set_register_cached(&D_00221270, 0x4E, 0x31000000 | (vram_layout[2] >> 13), 0);
}
