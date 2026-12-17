#include "common.h"

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0069DCD8(s32);
extern void func_00504F68(s32, s32);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern void func_L00_0071B3C8(u8 *);
extern void func_L00_00753190(u8 *);
extern void func_L00_00753168(s32);
extern void func_L00_00717B50(s32, s32, s32, s32, s32, s32, f32, f32, f32);
s32 D_002213CC = 0;
s32 D_002213C4 = 0;
s32 D_002213C8 = -1;
extern s32 D_00171D38[];
extern u8 D_0021F465;

void func_L00_007524B0(u8 *arg0) {
    s32 i;
    s32 v;

    func_L00_0071BE28(arg0, 0x17, 0xFFFFFFFF);
    func_L00_0069DCD8(2);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x1C, 0);
    func_00504F68(*(s32 *)(arg0 + 0x240) | 0x2A, 0);
    func_L00_0071BEB8(arg0, 0x43, 1, 0x15, 0x16);
    func_L00_0071BEB8(arg0, 0x44, 2, 3, 0xFFFFFFFF);
    func_L00_0071B3C8(arg0);
    (*(void (**)(u8 *, s32, s32))(*(u8 **)(*(u8 **)(arg0 + 0xE0) + 0x58) + 0x20))(*(u8 **)(arg0 + 0xE0), 2, 0);
    func_L00_00753190(arg0);
    *(s32 *)(arg0 + 0x260) = 1;
    func_L00_00753168(0xA);
    D_002213CC = 0;
    for (i = 4; i >= 0; i--) {
        *(s32 *)(arg0 + 0x26C + i * 4) = -1;
    }
    (*(s32 (**)(u8 *, s32, f32, f32))(*(u8 **)(*(u8 **)(arg0 + 0xB0) + 0x58) + 0x58))(*(u8 **)(arg0 + 0xB0), 1, 0.4f, 0.0f);
    D_0021F465 = 1;
    D_002213C4 = D_00171D38[3];
    v = (*(s32 (**)(u8 *))(*(u8 **)(*(u8 **)(arg0 + 0xD8) + 0x58) + 0xA8))(*(u8 **)(arg0 + 0xD8));
    D_002213C8 = v;
    func_L00_00717B50(v, 1, 0x118, 0x1E0, 0x50, 0x17C, 0.04f, -0.66f, -2.26f);
}
