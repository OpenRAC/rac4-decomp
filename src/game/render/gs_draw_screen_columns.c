#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* Packet indexing follows rac3-decomp func_003D13E8, src/boot_elf/text/3D13E8.c at d1b82739587f. */

extern void gs_add_register_write(s32 reg, u64 value, s32 retained_mode);
extern s32 screen_info[];
extern s16 display_settings[];
extern u8 *display_list_cursor;

/* Writes a packet of 32-pixel wide sprites covering the screen, with alpha blend and test
   registers set around it. */
void gs_draw_screen_columns(void) {
    s32 column_count;
    s32 qword_count;
    s32 left_x;
    s32 k;
    s32 i;
    s32 top_y;
    s32 bottom_y;
    s32 center_x;
    s32 center_y;
    s32 half_width;
    s32 half_height;
    u64 *packet;
    u8 *p;

    column_count = screen_info[0] >> 5;
    gs_add_register_write(0x42, 0x64, 0);
    qword_count = column_count + 5;
    *(s32 *)(display_list_cursor + 0x0) = qword_count | 0x10000000;
    *(s32 *)(display_list_cursor + 0x4) = 0;
    *(s32 *)(display_list_cursor + 0x8) = 0;
    *(s32 *)(display_list_cursor + 0xC) = qword_count | 0x50000000;
    p = display_list_cursor;
    packet = (u64 *)(p + 0x10);
    display_list_cursor = (u8 *)packet;
    ((u64 *)p)[2] = 0x1000000000000001ULL;
    packet[1] = 0xE;
    packet[2] = 0x35001;
    packet[3] = 0x47;
    packet[4] = 0x2400000000008001ULL;
    packet[5] = 0x10;
    packet[6] = 0x146;
    packet[7] = 0x80808080;
    packet[8] = (u64)(column_count | 0x8000) | 0x2400000000000000ULL;
    packet[9] = 0x44;
    center_x = (0x8000 - (display_settings[0xA8] << 3)) + (screen_info[2] << 4);
    center_y = (0x8000 - (display_settings[0xA9] << 3)) + (screen_info[3] << 4);
    half_width = screen_info[0] << 3;
    half_height = screen_info[1] << 3;
    left_x = center_x - half_width;
    top_y = center_y - half_height;
    bottom_y = center_y + half_height;
    i = 0;
    if (i < column_count) {
        k = 10;
        do {
            packet[k++] = (left_x + i * 0x200) | ((u64)(s64)top_y << 16);
            packet[k++] = (left_x + i * 0x200 + 0x200) | ((u64)(s64)bottom_y << 16);
            i++;
        } while (i < column_count);
    }
    display_list_cursor += column_count * 16 + 0x50;
}
