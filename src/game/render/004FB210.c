#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u64 f0[4];
    u64 f20;
} Type1;

s32 D_00220A24 = 0;
s32 D_00220A28 = 0;
s32 D_002209E4 = 256;
s32 D_002209E8 = 256;
s32 D_002209EC = 8;
s32 D_002209F0 = 8;
extern u64 D_0020D280[];
extern u64 D_0020DA80[];
extern s32 split_screen_mode;
extern u8 D_003DD3B8[];
extern s32 func_00448A68(s32);
extern void viewport_get_rect(s32, s32 *, s32 *, s32 *, s32 *);
extern void copy_aligned(void *, const void *, u32);
extern void gif_add_textured_rect_strips(u8 **, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Builds in the scratchpad the draw lists that copy each player's part of the screen into the two small targets, one of the
 * view's size and one of 64 by 64, and stores them in main memory. */
void func_004FB210(void) {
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
    texture = func_00448A68(0);
    packet = (u8 *)0x700000B0;
    copy_aligned((void *)0x70000000, D_003DD3B8, 0xB0);
    for (target = 0; target < 2; target++) {
        width = 0;
        height = 0;
        list = NULL;
        size = 0;
        length = NULL;
        switch (target) {
        case 0:
            if (players == 1) {
                D_002209E4 = 256;
                D_002209E8 = 256;
                D_002209EC = 8;
                D_002209F0 = 8;
            } else if (players == 2) {
                D_002209E4 = 256;
                D_002209E8 = 128;
                D_002209EC = 8;
                D_002209F0 = 7;
            } else {
                D_002209E4 = 128;
                D_002209E8 = 128;
                D_002209EC = 7;
                D_002209F0 = 7;
            }
            width = D_002209E4;
            height = D_002209E8;
            list = D_0020D280;
            length = &D_00220A24;
            size = 0x200;
            break;
        case 1:
            width = 64;
            height = 64;
            list = D_0020DA80;
            size = 0x200;
            length = &D_00220A28;
            break;
        }
        ((Type1 *)0x70000000)->f20 = ((u64)(width - 1) << 16) | ((u64)(height - 1) << 48);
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
