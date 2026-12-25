#include "common.h"
#include "names/game.h"

extern s32 text_get(s32);
extern void func_00497980(s32 arg0);
extern void func_0049F2F0(s32 arg0, void (*arg1)());
extern void func_0049F660(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern void func_004A0040(s32 arg0, s32 arg1, void *arg2);
extern void func_004A01D8(s32 arg0, s8 arg1);
extern void func_004A01F0(s32 arg0, s32 arg1);
extern void func_004A28D0();

extern u8 D_00171DF5[];
extern s32 D_003D9110[];

/* Builds the three-entry menu in the screen, highlighting the entry that matches the current
   setting, and plays sound 0xB. */
void func_004A2700(s32 screen) {
    D_003D9110[1] = text_get(0x150);
    D_003D9110[4] = text_get(0x151);
    D_003D9110[7] = text_get(0x152);
    switch (D_00171DF5[0]) {
    case 4:
        func_004A01F0(screen, 2);
        break;
    case 2:
        func_004A01F0(screen, 1);
        break;
    default:
        func_004A01F0(screen, 0);
        break;
    }
    func_0049F660(screen, 0.685f, 0.28f, 0.37109375f, 0.048076924f);
    func_004A01D8(screen, 0);
    func_004A0040(screen, 3, D_003D9110);
    func_0049F2F0(screen, func_004A28D0);
    func_00497980(0xB);
}
