#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 screen_info[];
extern s32 vram_frame_buffer_address[];
extern s16 display_settings[];
extern u8 *display_list_cursor;

/* Queues the GS packet that fills the screen with a colour: one untextured strip for every 32
   pixels of width, blended with a fixed alpha, then the test and alpha registers are restored. */
void screen_fill_color_blended(s32 color, s32 alpha) {
    s32 n = screen_info[0] >> 5;
    s32 w;
    s32 x;
    s32 k;
    s32 i;
    s32 top;
    s32 bottom;
    s32 screenX;
    s32 screenY;
    s32 halfWidth;
    s32 halfHeight;
    u64 *q;
    u8 *p;
    u8 *tag;

    w = n + 6;
    *(s32 *)(display_list_cursor + 0x0) = w | 0x10000000;
    *(s32 *)(display_list_cursor + 0x4) = 0;
    *(s32 *)(display_list_cursor + 0x8) = 0;
    *(s32 *)(display_list_cursor + 0xC) = w | 0x50000000;
    p = display_list_cursor;
    display_list_cursor = p + 0x10;
    q = (u64 *)display_list_cursor;
    ((u64 *)p)[2] = 0x10A3400000000004ULL;
    q[1] = 0xE;
    q[2] = (vram_frame_buffer_address[0] >> 13) | 0x80000;
    q[3] = 0x4C;
    q[4] = ((u64)alpha << 32) | 0x64;
    q[5] = 0x42;
    q[6] = 0x35801;
    q[7] = 0x47;
    q[8] = (u32)((color & 0xFFFFFF) | 0x80000000);
    q[9] = 1;
    q[10] = (u64)(n | 0x8000) | 0x2400000000000000ULL;
    q[11] = 0x44;
    screenX = (0x8000 - (display_settings[0xA8] << 3)) + (screen_info[2] << 4);
    screenY = (0x8000 - (display_settings[0xA9] << 3)) + (screen_info[3] << 4);
    halfWidth = screen_info[0] << 3;
    halfHeight = screen_info[1] << 3;
    x = screenX - halfWidth;
    top = screenY - halfHeight;
    bottom = screenY + halfHeight;
    k = 12;
    i = 0;
    if (i < n) {
        do {
        q[k++] = (x + i * 0x200) | ((u64)(s64)top << 16);
        q[k++] = (x + i * 0x200 + 0x200) | ((u64)(s64)bottom << 16);
            i++;
        } while (i < n);
    }
    display_list_cursor = (u8 *)(q + k);
    *(s32 *)(display_list_cursor + 0x0) = 0x10000003;
    *(s32 *)(display_list_cursor + 0x4) = 0;
    *(s32 *)(display_list_cursor + 0x8) = 0x13000000;
    *(s32 *)(display_list_cursor + 0xC) = 0x50000003;
    tag = display_list_cursor;
    display_list_cursor = tag + 0x10;
    q = (u64 *)display_list_cursor;
    ((u64 *)tag)[2] = 0x1000000000008002ULL;
    q[1] = 0xE;
    q[2] = 0x5360B;
    q[3] = 0x47;
    q[4] = 0x8000000044ULL;
    q[5] = 0x42;
    display_list_cursor += 0x30;
}
