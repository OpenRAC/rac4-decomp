/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 D_L14_0022268C;
extern u8 D_00222620[];
extern u128 func_004FE080(u128, f32);
extern s32 func_00472560(s32);
extern u128 func_L01_0059EF68(u8 *, u128, f32, f32, f32);
extern void func_L01_00552B30(u8 *, u128, u128, f32, f32, f32, s32, s32, s32, s32, s32);
extern s16 func_004E1F90(s32, s32, u8 *);

// While D_L14_0022268C is below 0.9: three times, when func_00472560 (11, 9, 11) returns 0,
// gets a point from func_L01_0059EF68 (offsets scaled by the moby's +0x70) and passes it to
// func_L01_00552B30 with the value from func_004FE080, then calls func_004E1F90(0, 0, moby).
// The vector passed to func_L01_0059EF68 is the previous result (unset the first time).
void func_L14_003EC360(u8 *moby) {
    u128 pos[1];
    u128 val;

    if (D_L14_0022268C < 0.9f) {
        val = func_004FE080(*(u128 *)(moby + 0xD0), 0.10000001f);
        if (func_00472560(11) == 0) {
            pos[0] = func_L01_0059EF68(moby, pos[0], *(f32 *)(moby + 0x70) * 10.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70) * 5.0f);
            func_L01_00552B30(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            func_004E1F90(0, 0, moby);
        }
        if (func_00472560(9) == 0) {
            pos[0] = func_L01_0059EF68(moby, pos[0], *(f32 *)(moby + 0x70) * 6.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70) * -5.0f);
            func_L01_00552B30(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            func_004E1F90(0, 0, moby);
        }
        if (func_00472560(11) == 0) {
            pos[0] = func_L01_0059EF68(moby, pos[0], *(f32 *)(moby + 0x70) * -7.0f, *(f32 *)(moby + 0x70) * 9.0f,
                                       *(f32 *)(moby + 0x70));
            func_L01_00552B30(D_00222620, pos[0], val, 0.15f, 0.083333336f, 0.0f, 3, 2, 30, 0xFE5050, 0);
            func_004E1F90(0, 0, moby);
        }
    }
}
