#include "common.h"

extern s32 D_0021E728;
extern u8 D_00171E6B[];
f32 D_0021E260 = 0;
extern u8 D_00223710[];
extern s32 D_001D3FC0[];
extern u32 D_004CF2D8[];
extern f32 D_00222290;
extern f32 D_00222294;

extern void func_004492A8(s32);
extern void func_L00_005AFA40(s32);
extern void func_00448DC8(void);
extern void func_004E88B8(s32, u64, s32);
extern u32 func_004993A8(f32 *, u32, f32, u32);
extern s32 func_00464FB8(void *);
extern s32 func_004490A8(s32);
extern f32 *func_00449060(s32);
extern s32 func_00499688(s32);
extern void func_0044B8F8(void *, f32, f32, f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0044BD28(void *, u32, s32);
extern void func_0044A540(s32, s32, s32, s32, u64);
extern void func_00454B50(void);
extern void func_004976D0(s32);
extern void func_004493D8(void);

void func_L00_00594AC8(void) {
    u8 buf[0x20];
    u32 pulse;
    s32 tex0;
    s32 tex1;
    f32 *p;
    u32 col;
    s32 tex;

    func_004492A8(0);
    func_L00_005AFA40(0);
    func_00448DC8();
    func_004E88B8(0x47, 0x33001, 0);
    if (D_0021E728 == 1) {
        if (D_00171E6B[0] != 0) {
            pulse = func_004993A8(&D_0021E260, 0x80404040, 0.01f, 0xA0D0D0D0);
            tex0 = func_00464FB8(D_00223710);
            tex1 = func_00464FB8(D_00223710 + 0x4800);
            p = func_00449060(func_004490A8(0));
            col = D_004CF2D8[func_00499688(0)] | 0x80000000;
            func_0044B8F8(buf, p[1] * (f32)D_001D3FC0[0], 0.0f, (f32)D_001D3FC0[0], (f32)(D_001D3FC0[1] >> 1));
            func_0044BD28(buf, func_00454480(col, -0x80000000, D_00222290), tex0);
            func_0044BD28(buf, func_00454480(pulse, -0x80000000, D_00222290), tex1);
            p = func_00449060(func_004490A8(1));
            col = D_004CF2D8[func_00499688(1)] | 0x80000000;
            func_0044B8F8(buf, 0.0f, (f32)((D_001D3FC0[1] >> 1) + 1), p[0] * (f32)D_001D3FC0[0], (f32)D_001D3FC0[1]);
            func_0044BD28(buf, func_00454480(col, -0x80000000, D_00222294), tex0);
            func_0044BD28(buf, func_00454480(pulse, -0x80000000, D_00222294), tex1);
        }
        func_0044A540(D_001D3FC0[1] >> 1, (D_001D3FC0[1] >> 1) + 1, 0, D_001D3FC0[0], 0x80000000);
    } else if (D_0021E728 == 2) {
        func_0044A540((D_001D3FC0[1] >> 1) - 1, D_001D3FC0[1] >> 1, 0, D_001D3FC0[0], 0x80000000);
        func_0044A540(0, D_001D3FC0[1], (D_001D3FC0[0] >> 1) - 1, D_001D3FC0[0] >> 1, 0x80000000);
        tex = func_00464FB8(D_00223710);
        func_0044B8F8(buf, (f32)(D_001D3FC0[0] >> 1), 0.0f, (f32)D_001D3FC0[0], (f32)((D_001D3FC0[1] >> 1) - 1));
        func_0044BD28(buf, 0x80808080, tex);
    } else if (D_0021E728 == 3) {
        func_0044A540(0, D_001D3FC0[1], 0xFF, 0x100, 0x80000000);
        func_0044A540((D_001D3FC0[1] >> 1) - 1, D_001D3FC0[1] >> 1, 0, 0x200, 0x80000000);
    }
    func_00454B50();
    func_004976D0(4);
    func_004493D8();
}
