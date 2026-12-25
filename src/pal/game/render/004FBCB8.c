/* cflags: -O2 -G8 */
#include "common.h"
#include "vu0.h"
#include "pal/command_buffer.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    f32 f44;
    f32 f48;
} Config;

extern Config D_00328A40;
extern u8 *display_list_cursor;
extern s32 D_0021DF5C;
extern s32 D_0021DF60;
extern s32 D_0021DF84;
extern s32 D_0021DF8C;
extern void gif_draw_texture_to_target(PalCommandCursor *, s32, s32, s32, s32, s32, s32, s32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Draws the effect's part of the screen, scaled and offset, into a 256x256 buffer. */
void func_004FBCB8(void)
{
    PalCommandCursor cursor;
    u8 *start = display_list_cursor + 0x10;
    s32 x0 = D_00328A40.f34 << 4;
    s32 y0 = D_00328A40.f38 << 4;
    s32 x1 = D_00328A40.f3C << 4;
    s32 y1 = D_00328A40.f40 << 4;
    s32 offset_u = ((s32)(D_00328A40.f44 * 256.0f) << 4) - 8;
    s32 offset_v = ((s32)(D_00328A40.f48 * 256.0f) << 4) - 8;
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
    if (D_0021DF5C & (D_0021DF5C - 1)) {
        log_w = 31 - plzcw_asm(D_0021DF5C);
    } else {
        log_w = 30 - plzcw_asm(D_0021DF5C);
    }
    if (D_0021DF60 & (D_0021DF60 - 1)) {
        log_h = 31 - plzcw_asm(D_0021DF60);
    } else {
        log_h = 30 - plzcw_asm(D_0021DF60);
    }
    gif_draw_texture_to_target(&cursor, D_0021DF8C, D_0021DF5C, D_0021DF60, D_0021DF5C >> 6,
                  log_w, log_h, D_0021DF84, 256, 256, 4, 0x98, 0x98, offset_u + 0xA0, offset_v + 0xA0,
                  x0, y0, x1, y1);
    qword_count = (u32)((u8 *)cursor.pairs - start) >> 4;
    ((u32 *)display_list_cursor)[0] = qword_count | 0x10000000;
    ((u32 *)display_list_cursor)[1] = 0;
    ((u32 *)display_list_cursor)[2] = 0;
    ((u32 *)display_list_cursor)[3] = qword_count | 0x50000000;
    display_list_cursor += (qword_count << 4) + 0x10;
}
