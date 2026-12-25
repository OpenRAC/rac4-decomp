#include "common.h"
#include "names/pal/game_data.h"
extern s32 D_0021DFB0;
extern u32 *display_list_cursor;
extern u8 D_0020F480[];
extern s32 D_00222070, D_00222080, D_0021DF78;
s32 D_00220A70 = 128;
s32 D_00220A5C = 0;
extern void func_004F97F8(s32, s32, s32, s32, s32, s32, u32, u32);
/* Appends a fixed packet and then draws a 256x256 effect buffer over the screen. */
void func_004FBB28(void)
{
    display_list_cursor[0] = (D_0021DFB0 >> 4) | 0x30000000;
    display_list_cursor[1] = (u32)D_0020F480;
    display_list_cursor[2] = D_00222070 | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    D_00222070 += D_00222080;
    display_list_cursor += 4;
    func_004F97F8(D_0021DF78, 256, 256, 1, 0, D_00220A70, 0x00808080, 0x00ffffff);
    D_00220A5C = 0;
}
