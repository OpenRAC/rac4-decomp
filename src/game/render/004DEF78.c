/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 *display_list_cursor;
extern u8 *D_00221CF8;
extern u8 *D_00221CF4;
extern s32 vram_alloc_base;
extern s32 vram_alloc_ptr;
extern void func_00469968(void);
extern u8 *func_004E7B88(void);

/* Closes the sky part of the display list: links the reserved tag around the uploads and
   restores the video memory allocation pointer. */
void func_004DEF78(void)
{
    s32 tag;
    u8 *tag_ptr;

    D_00221CF8 = display_list_cursor;
    tag = 0x20000000;
    display_list_cursor += 16;
    *(s32 *)D_00221CF4 = tag;
    tag_ptr = D_00221CF4;
    *(u8 **)(tag_ptr + 4) = display_list_cursor;
    *(s32 *)(D_00221CF4 + 8) = 0;
    *(s32 *)(D_00221CF4 + 12) = 0;
    func_00469968();
    func_004E7B88();
    *(s32 *)display_list_cursor = tag;
    *(u8 **)(display_list_cursor + 4) = D_00221CF4 + 16;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
    *(s32 *)D_00221CF8 = tag;
    *(u8 **)(D_00221CF8 + 4) = display_list_cursor;
    *(s32 *)(D_00221CF8 + 8) = 0;
    *(s32 *)(D_00221CF8 + 12) = 0;
    vram_alloc_ptr = vram_alloc_base;
}
