#include "common.h"

extern s8 D_003F3D78[];
extern s8 D_003F3E78[];

s32 D_00220A44 = 0;
s32 D_00220A48 = 0;
s32 D_00220A4C = 0;
s32 D_00220A50 = 0;
s32 D_00220A54 = 0;
s32 D_00220A58 = 0;
u8 D_00220A5C = 0;
u8 D_00220A5D = 0;
u8 D_00220A5E = 0;
u8 D_00220A5F = 0;
u8 D_00220A60 = 0;

/* Resets the menu selection state to -1 and clears its flags and strings. */
void func_L00_0070A618(void) {
    D_00220A44 = -1;
    D_00220A48 = -1;
    D_00220A4C = -1;
    D_00220A50 = -1;
    D_00220A54 = -1;
    D_00220A58 = -1;
    D_003F3D78[0] = 0;
    D_003F3E78[0] = 0;
    D_00220A5C = 0;
    D_00220A5D = 0;
    D_00220A5E = 0;
    D_00220A5F = 0;
    D_00220A60 = 0;
}
