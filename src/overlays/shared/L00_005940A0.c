#include "common.h"

extern s32 D_0021E6A8;
extern u8 D_00171DEB[];
f32 D_0021E1E0 = 0;
extern u8 D_00223610[];
extern s32 D_001D3F40[];
extern u32 D_004CEFD8[];
extern f32 D_00222190;
extern f32 D_00222194;

extern void func_00448C68(s32);
extern void func_L00_005AEA40(s32);
extern void func_00448788(void);
extern void func_004E7990(s32, u64, s32);
extern u32 func_00498670(f32 *, u32, f32, u32);
extern s32 func_00464778(void *);
extern s32 func_00448A68(s32);
extern f32 *func_00448A20(s32);
extern s32 func_00498950(s32);
extern void func_0044B250(void *, f32, f32, f32, f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0044B680(void *, u32, s32);
extern void func_00449E98(s32, s32, s32, s32, u64);
extern void func_00454338(void);
extern void func_00496A78(s32);
extern void func_00448D98(void);

void func_L00_005940A0(void) {
    u8 buf[0x20];
    u32 pulse;
    s32 tex0;
    s32 tex1;
    f32 *p;
    u32 col;
    s32 tex;

    func_00448C68(0);
    func_L00_005AEA40(0);
    func_00448788();
    func_004E7990(0x47, 0x33001, 0);
    if (D_0021E6A8 == 1) {
        if (D_00171DEB[0] != 0) {
            pulse = func_00498670(&D_0021E1E0, 0x80404040, 0.01f, 0xA0D0D0D0);
            tex0 = func_00464778(D_00223610);
            tex1 = func_00464778(D_00223610 + 0x4800);
            p = func_00448A20(func_00448A68(0));
            col = D_004CEFD8[func_00498950(0)] | 0x80000000;
            func_0044B250(buf, p[1] * (f32)D_001D3F40[0], 0.0f, (f32)D_001D3F40[0], (f32)(D_001D3F40[1] >> 1));
            func_0044B680(buf, func_00453C68(col, -0x80000000, D_00222190), tex0);
            func_0044B680(buf, func_00453C68(pulse, -0x80000000, D_00222190), tex1);
            p = func_00448A20(func_00448A68(1));
            col = D_004CEFD8[func_00498950(1)] | 0x80000000;
            func_0044B250(buf, 0.0f, (f32)((D_001D3F40[1] >> 1) + 1), p[0] * (f32)D_001D3F40[0], (f32)D_001D3F40[1]);
            func_0044B680(buf, func_00453C68(col, -0x80000000, D_00222194), tex0);
            func_0044B680(buf, func_00453C68(pulse, -0x80000000, D_00222194), tex1);
        }
        func_00449E98(D_001D3F40[1] >> 1, (D_001D3F40[1] >> 1) + 1, 0, D_001D3F40[0], 0x80000000);
    } else if (D_0021E6A8 == 2) {
        func_00449E98((D_001D3F40[1] >> 1) - 1, D_001D3F40[1] >> 1, 0, D_001D3F40[0], 0x80000000);
        func_00449E98(0, D_001D3F40[1], (D_001D3F40[0] >> 1) - 1, D_001D3F40[0] >> 1, 0x80000000);
        tex = func_00464778(D_00223610);
        func_0044B250(buf, (f32)(D_001D3F40[0] >> 1), 0.0f, (f32)D_001D3F40[0], (f32)((D_001D3F40[1] >> 1) - 1));
        func_0044B680(buf, 0x80808080, tex);
    } else if (D_0021E6A8 == 3) {
        func_00449E98(0, D_001D3F40[1], 0xFF, 0x100, 0x80000000);
        func_00449E98((D_001D3F40[1] >> 1) - 1, D_001D3F40[1] >> 1, 0, 0x200, 0x80000000);
    }
    func_00454338();
    func_00496A78(4);
    func_00448D98();
}
