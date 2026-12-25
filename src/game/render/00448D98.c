/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/game_data.h"

extern u8 *display_list_cursor;
extern u8 *D_00221200;
extern u8 *D_002211FC;
extern void func_00469968(void);
extern u8 *func_004E7B88(void);

/* Closes the upload section: links the tag slot reserved at the start of the frame to the
   uploads queued now and back again, so they run first. */
void func_00448D98(void)
{
    s32 tag;
    u8 *packet;

    D_00221200 = display_list_cursor;
    tag = 0x20000000;
    display_list_cursor += 16;
    *(s32 *)D_002211FC = tag;
    packet = D_002211FC;
    *(u8 **)(packet + 4) = display_list_cursor;
    *(s32 *)(D_002211FC + 8) = 0;
    *(s32 *)(D_002211FC + 12) = 0;
    func_00469968();
    func_004E7B88();
    *(s32 *)display_list_cursor = tag;
    *(u8 **)(display_list_cursor + 4) = D_002211FC + 16;
    *(s32 *)(display_list_cursor + 8) = 0;
    *(s32 *)(display_list_cursor + 12) = 0;
    display_list_cursor += 16;
    *(s32 *)D_00221200 = tag;
    *(u8 **)(D_00221200 + 4) = display_list_cursor;
    *(s32 *)(D_00221200 + 8) = 0;
    *(s32 *)(D_00221200 + 12) = 0;
}
