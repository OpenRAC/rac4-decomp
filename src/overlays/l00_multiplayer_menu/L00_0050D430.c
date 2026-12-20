/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
/* Kotor: from Dot's near miss E:\Scratch\dot_worker_save_lead\func_L00_0050D430.c, shaped like src/overlays/l00_multiplayer_menu/L00_0050CCF8.c. */

extern u8 D_004A1E98[];
extern u8 D_004A1F88[];
extern u8 D_0049E690[];
extern u8 D_00532FF0[];
extern u8 *func_L00_0050CB68(u8 *, u8 *);
extern s32 func_L00_0050D2E0(void *, void **, u8 *, u8 *, s32 *, u8 *, void *);

/* Builds two 8-byte keys XORed with D_0049E690 and hands them, a table pair and a length of 8 to func_L00_0050D2E0. */
s32 func_L00_0050D430(void *arg0, void *arg1)
{
    void *tables[3] = {D_004A1E98, D_004A1F88, 0};
    u8 key1[8] = {0x14, 0x90, 0x05, 0xDF, 0x74, 0x18, 0xE5, 0x06};
    u8 key2[8] = {0x15, 0x96, 0x14, 0xDF, 0x2D, 0xA5, 0x35, 0x21};
    s32 len = 8;

    return func_L00_0050D2E0(arg0, tables, func_L00_0050CB68(D_0049E690, key1), func_L00_0050CB68(D_0049E690, key2), &len, D_00532FF0, arg1);
}
