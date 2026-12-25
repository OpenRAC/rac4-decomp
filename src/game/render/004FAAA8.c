#include "common.h"
#include "names/game_data.h"
extern s32 D_0021DF28;
extern u32 *display_list_cursor;
extern u8 D_0020F400[];
extern s32 D_00221F70, D_00221F80, D_0021DEF0;
s32 D_002209D0 = 128;
s32 D_002209BC = 0;
extern void func_004F8778(s32, s32, s32, s32, s32, s32, u32, u32);
/* Appends a fixed packet and then draws a 256x256 effect buffer over the screen. */
void func_004FAAA8(void)
{
    display_list_cursor[0] = (D_0021DF28 >> 4) | 0x30000000;
    display_list_cursor[1] = (u32)D_0020F400;
    display_list_cursor[2] = D_00221F70 | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    D_00221F70 += D_00221F80;
    display_list_cursor += 4;
    func_004F8778(D_0021DEF0, 256, 256, 1, 0, D_002209D0, 0x00808080, 0x00ffffff);
    D_002209BC = 0;
}
