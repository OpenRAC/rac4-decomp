#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 frame_buffer_address;
    s32 depth_buffer_address;
} VramLayout;

extern VramLayout vram_layout;
extern void gs_add_register_write(s32, u64, s32);

/* Sets up the drawing registers, draws 32 pairs of vertical strips from one buffer to the other, and restores the registers with the
 * given colour. */
void gs_draw_screen_columns_level(s32 red, s32 green, s32 blue) {
    s32 left = 8;
    s32 strip = 62;
    s32 right = 0x100;
    s32 u_right = 0x88;
    s32 u_left = 8;
    s32 u_width = 128;
    s32 left_width = 8;
    s32 right_width = 128;

    gs_add_register_write(0x4D, (u64)((vram_layout.frame_buffer_address >> 13) | 0x2080000) | 0x3FFF00000000UL, 0);
    gs_add_register_write(0x4F, (u64)((vram_layout.depth_buffer_address >> 13) | 0x31000000) | 0x100000000UL, 0);
    gs_add_register_write(0x48, 0x30000, 0);
    gs_add_register_write(0x19, 0, 0);
    gs_add_register_write(0x41, 0x33F000001FF0000UL, 0);
    gs_add_register_write(0x3F, 0, 0);
    gs_add_register_write(0x15, 0, 0);
    gs_add_register_write(7, (u64)((vram_layout.frame_buffer_address >> 8) | 0x28220000) | 0xE80000000UL, 0);
    gs_add_register_write(0, 0x316, 0);
    gs_add_register_write(1, 0x3F80000080808080UL, 0);
    for (; strip >= 0; strip -= 2) {
        gs_add_register_write(3, u_left | 0x80000, 0);
        gs_add_register_write(5, left << 4, 0);
        gs_add_register_write(3, u_right | 0x34080000, 0);
        gs_add_register_write(5, right | 0x34000000, 0);
        u_left += u_width * 2;
        left += left_width * 2;
        u_right += u_width * 2;
        right += right_width * 2;
    }
    gs_add_register_write(0x47, 0x30000, 0);
    gs_add_register_write(1, (u64)red | ((u64)green << 8) | ((u64)blue << 16) | 0x3F80000080000000UL, 0);
    gs_add_register_write(0x42, 0x8000000098UL, 0);
    gs_add_register_write(0, 0x146, 0);
    gs_add_register_write(5, 0x7FFF73007000UL, 0);
    gs_add_register_write(5, 0x7FFF8D009000UL, 0);
}
