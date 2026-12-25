#include "common.h"
#include "pal/display_00206AC0.h"

extern s32 D_0021DEF4;
extern s32 D_00222C10;
s32 D_L01_002211B0 = 0;
s32 D_L01_002211B4 = 0;
s32 D_L01_002211B8 = 0;
s32 D_002211BC = 0;
s32 D_002211C0 = 0;
s32 D_002211C4 = 0;
s32 D_L01_002211C8 = 0;
s32 D_L01_002211CC = 0;
s32 D_L01_002211D0 = 0;
s32 D_L01_002211D4 = 0;
s32 D_L01_002211D8 = 0;
s32 D_002211DC = 0;
s32 D_002211E0 = 0;
s32 D_002211E4 = 0;
s32 D_002211E8 = 0;
extern void func_L00_0067CB38(void);
extern void func_0044E528(void *, s32, s64, s32);
extern u64 func_004495D8(s32, s32);
extern void func_0044A728(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

void func_L01_00421C08(s32 arg0, s32 arg1, s32 alpha) {
    u64 tex;
    u64 color;

    func_L00_0067CB38();
    if (D_0021DEF4 != 0) {
        D_002211E8 = -1;
        D_002211E0 = 0xEC;
        D_002211E4 = 0xF0;
    }
    func_0044E528(&D_00222C10, 0x47, 0x513F1, 0);
    func_0044E528(&D_00222C10, 0x42, D_L01_002211B8 | ((s64)D_002211BC << 2) | ((s64)D_002211C0 << 4) | ((s64)D_002211C4 << 6) | 0x8000000000LL, 0);
    tex = func_004495D8(D_L01_002211B0, 1);
    color = (alpha << 24) | 0x7F7F7F;
    func_0044A728(0, 0, (s32)(D_00206AC0.width * 0.5f), (s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(D_00206AC0.width, 0, -(s32)(D_00206AC0.width * 0.5f), (s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(0, D_00206AC0.height, (s32)(D_00206AC0.width * 0.5f), -(s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(D_00206AC0.width, D_00206AC0.height, -(s32)(D_00206AC0.width * 0.5f), -(s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044E528(&D_00222C10, 0x42, D_L01_002211B8 | ((s64)D_002211BC << 2) | ((s64)D_002211C0 << 4) | ((s64)D_002211C4 << 6) | 0x8000000000LL, 0);
    func_0044E528(&D_00222C10, 0x42, D_L01_002211C8 | ((s64)D_L01_002211CC << 2) | ((s64)D_L01_002211D0 << 4) | ((s64)D_L01_002211D4 << 6) | 0x8000000000LL, 0);
    func_0044A728(0, 0, D_00206AC0.width, D_00206AC0.height, D_L01_002211D8, D_002211DC, D_002211E0, D_002211E4, D_L01_002211B4, func_004495D8(D_002211E8, 1));
}
