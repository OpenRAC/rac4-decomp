#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u64 f0[4];
    u64 scissor;
} Type1;

s32 D_00220A24 = 0;
s32 D_00220A28 = 0;
s32 view_copy_width = 256;
s32 view_copy_height = 256;
s32 view_copy_width_log2 = 8;
s32 view_copy_height_log2 = 8;
extern u64 screen_view_copy_list_first[];
extern u64 screen_view_copy_list_second[];
extern s32 split_screen_mode;
extern u8 screen_effects_view_copy_packet[];
extern s32 viewport_layout_for_view(s32);
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void copy_aligned(void *, const void *, u32);
extern void gif_add_textured_rect_strips(u8 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Builds in the scratchpad the draw lists that copy each player's part of the screen into the two small targets, one of the
 * view's size and one of 64 by 64, and stores them in main memory. */
void screen_effects_build_view_copy_lists(void) {
    u8 players = 1;
    s32 texture;
    s32 target;
    s32 player;
    s32 width;
    s32 height;
    s32 size;
    s32 *length;
    s32 count;
    u64 *list;
    u64 *p;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    u8 *end;
    u8 *packet;
    u8 *start;
    s32 right;
    s32 bottom;

    switch (split_screen_mode) {
    case 0:
        break;
    case 1:
        players = 2;
        break;
    case 2:
        players = 3;
        break;
    case 3:
        players = 4;
        break;
    }
    start = (u8 *)0x700000B0;
    texture = viewport_layout_for_view(0);
    packet = (u8 *)0x700000B0;
    copy_aligned((void *)0x70000000, screen_effects_view_copy_packet, 0xB0);
    for (target = 0; target < 2; target++) {
        width = 0;
        height = 0;
        list = NULL;
        size = 0;
        length = NULL;
        switch (target) {
        case 0:
            if (players == 1) {
                view_copy_width = 256;
                view_copy_height = 256;
                view_copy_width_log2 = 8;
                view_copy_height_log2 = 8;
            } else if (players == 2) {
                view_copy_width = 256;
                view_copy_height = 128;
                view_copy_width_log2 = 8;
                view_copy_height_log2 = 7;
            } else {
                view_copy_width = 128;
                view_copy_height = 128;
                view_copy_width_log2 = 7;
                view_copy_height_log2 = 7;
            }
            width = view_copy_width;
            height = view_copy_height;
            list = screen_view_copy_list_first;
            length = &D_00220A24;
            size = 0x200;
            break;
        case 1:
            width = 64;
            height = 64;
            list = screen_view_copy_list_second;
            size = 0x200;
            length = &D_00220A28;
            break;
        }
        ((Type1 *)0x70000000)->scissor = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
        p = (u64 *)(packet + ((width >> 5) * 32 + 16));
        right = width << 4;
        bottom = height << 4;
        *p++ = 0x1000000000008002;
        *p++ = 0xE;
        *p++ = 0;
        *p++ = 0x3F;
        *p++ = 0;
        *p++ = 0x45;
        count = (s32)p - 0x70000000;
        *length = count;
        for (player = 0; player < players; player++) {
            viewport_get_rect(texture + player, &x, &y, &w, &h);
            end = start;
            gif_add_textured_rect_strips(&end, 0, 0, x << 4, y << 4, right, bottom, w << 4, h << 4, 0);
            copy_aligned(list, (void *)0x70000000, count);
            list += size >> 3;
        }
    }
}
