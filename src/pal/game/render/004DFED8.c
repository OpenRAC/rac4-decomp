/* cflags: -fno-schedule-insns */
/* Reference: OpenRAC/rac2-decomp @ 99f35ac2c084fc59cdf3d631f8f960a825e7a49c; func_002E3820 (src/game/002E3820-rc2.c).
 * Independently reconstructed and checked against RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 *display_list_cursor;
extern u8 *D_00221DF8;
extern u8 *D_00221DF4;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern void func_0046A228(void);
extern u8 *func_004E8AB0(void);

/* Closes the sky part of the display list: links the reserved tag around the uploads and
   restores the video memory allocation pointer. */
/* PAL retail reconstruction; related command-chain algorithm is RAC2
 * 002E3820, src/game/002E3820-rc2.c. */
void func_004DFED8(void)
{
    s32 tag;
    u8 *tag_ptr;

    D_00221DF8 = display_list_cursor;
    tag = 0x20000000;
    display_list_cursor += 16;
    *(s32 *)D_00221DF4 = tag;
    tag_ptr = D_00221DF4;
    *(u8 **)(tag_ptr + 4) = display_list_cursor;
    *(s32 *)(D_00221DF4 + 8) = 0;
    *(s32 *)(D_00221DF4 + 12) = 0;
    func_0046A228();
    func_004E8AB0();
    *(s32 *)display_list_cursor = tag;
    *(u8 **)(display_list_cursor + 4) = D_00221DF4 + 16;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
    *(s32 *)D_00221DF8 = tag;
    *(u8 **)(D_00221DF8 + 4) = display_list_cursor;
    *(s32 *)(D_00221DF8 + 8) = 0;
    *(s32 *)(D_00221DF8 + 12) = 0;
    vram_alloc_ptr = vram_alloc_base;
}
