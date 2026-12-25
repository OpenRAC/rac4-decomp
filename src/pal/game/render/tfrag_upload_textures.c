#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* Reference: OpenRAC/OpenRAC@73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde
 * OpenRAC/games/rac3/ntsc/src/frontbin/3C9888.c func_003C99D0.
 * Independently reconstructed from RAC4 PAL retail. */

extern u32 *display_list_cursor, *D_00221E2C;
extern s32 vram_alloc_ptr, D_00221E34;
extern void func_004E4B68(void), func_004E8AB0(void);
extern s32 func_004E4CD0(s32);
/* Uploads the terrain textures: links a side chain into the DMA list, fills it, and keeps the
   largest amount of texture memory used. */
void tfrag_upload_textures(void)
{
    u32 *saved = display_list_cursor;
    s32 size;
    display_list_cursor += 4;
    D_00221E2C[0] = 0x20000000;
    D_00221E2C[1] = (u32)display_list_cursor;
    D_00221E2C[2] = 0;
    D_00221E2C[3] = 0;
    func_004E4B68();
    size = func_004E4CD0(vram_alloc_ptr);
    func_004E8AB0();
    if (D_00221E34 < size)
        D_00221E34 = size;
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (u32)(D_00221E2C + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    saved[0] = 0x20000000;
    saved[1] = (u32)display_list_cursor;
    saved[2] = 0;
    saved[3] = 0;
}
