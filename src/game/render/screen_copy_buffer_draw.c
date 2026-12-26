#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 width;
    s32 height;
    s32 x;
    s32 y;
} View;

typedef struct {
    u8 pad0[0x150];
    s16 x;
    s16 y;
} Screen;

extern u32 *display_list_cursor;
extern View screen_info;
extern Screen display_settings;
extern u32 screen_copy_packet[];
extern u32 screen_copy_fill_color[];
extern u32 screen_copy_packet_flagged[];

/* Covers the screen with the current copy buffer in 32 pixel wide strips; when the view fills the
   whole screen, only chains in the prebuilt packet instead. */
void screen_copy_buffer_draw(s32 flag) {
    u64 *q;
    s32 top;
    s32 bottom;
    s32 strips;
    s32 i;
    s32 x;
    s32 y;
    s32 half;
    s32 n;

    if (display_list_cursor == 0) {
        return;
    }
    if (screen_info.width == display_settings.x && screen_info.height == display_settings.y) {
        display_list_cursor[0] = 0x30000015;
        display_list_cursor[1] = flag ? (u32)screen_copy_packet_flagged : (u32)screen_copy_packet;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000015;
        display_list_cursor += 4;
    } else {
        q = (u64 *)display_list_cursor + 2;
        *q++ = 0x1083400000000002ULL;
        *q++ = 0xE;
        *q++ = 0x30000;
        *q++ = 0x47;
        *q++ = flag == 0 ? screen_copy_fill_color[0] : 0;
        *q++ = 1;
        strips = screen_info.width >> 5;
        *q++ = (u64)(strips | 0x8000) | 0x2400000000000000ULL;
        *q++ = 0x44;
        half = 0x8000;
        x = (screen_info.x << 4) + half - display_settings.x * 8 - screen_info.width * 8;
        y = (screen_info.y << 4) + half - display_settings.y * 8;
        top = y - screen_info.height * 8;
        bottom = y + screen_info.height * 8;
        for (i = 0; i < strips; i++) {
            *q++ = (x + i * 0x200) | ((u64)top << 16);
            *q++ = (x + (i + 1) * 0x200) | ((u64)bottom << 16);
        }
        n = (((s32)q - (s32)display_list_cursor) >> 4) - 1;
        display_list_cursor[0] = n | 0x10000000;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = n | 0x50000000;
        display_list_cursor = (u32 *)q;
    }
}
