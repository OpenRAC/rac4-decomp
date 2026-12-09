#include "common.h"

extern u8 D_32FB70[];
extern void func_00659E90(s32, s32);
extern void func_00659F80(s32, s32);
extern void func_0065A238(s32, s32);
extern void func_0065A538(s32, f32, f32);
extern s32 func_L00_0069C7A8(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);

/* Arms the timer block at D_32FB70 when arg0 is set, then issues the setup calls; restores the saved state. */
void func_L01_005E5AD8(s32 arg0, s32 arg1, f32 fparg0) {
    s32 temp_s2 = func_L00_0069DC90();

    func_L00_0069DC48(4);
    if (arg0 != 0) {
        u8 *p;

        func_L00_0069D028(0xE0001, 1);
        p = D_32FB70;
        *(f32 *)(p + 0x8) = 2.0f;
        *(f32 *)(p + 0xC) = fparg0;
        *(s32 *)(p + 0x4) = arg1;
        *(s32 *)(p + 0x24) = *(s32 *)(p + 0x24) | 1;
        func_00659E90(0xE0001, arg0);
        func_0065A238(0xE0001, 1);
        func_00659F80(0xE0001, arg1);
        func_L00_0069C7A8(0xE0001, 0x40000000);
        func_0065A538(0xE0001, fparg0, fparg0);
    }
    func_L00_0069DC48(temp_s2);
}
