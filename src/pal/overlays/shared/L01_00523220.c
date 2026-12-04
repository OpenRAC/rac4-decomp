#include "common.h"
#include "pal/display_00206AC0.h"

extern s32 D_0021DEF4;
extern s32 D_00222C10;
s32 D_00222980 = 0;
s32 D_00222984 = 0;
s32 D_00222988 = 0;
extern void func_L00_0067CB38(void);
extern void func_0044E528(void *, s32, s64, s32);
extern u64 func_004495D8(s32, s32);
extern void func_0044A728(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

void func_L01_00523220(void) {
    u64 tex;
    u64 color;

    func_L00_0067CB38();
    if (D_0021DEF4 != 0) {
        D_00222988 = -1;
        D_00222980 = 0xEC;
        D_00222984 = 0xF0;
    }
    func_0044E528(&D_00222C10, 0x47, 0x513F1, 0);
    color = 0x647F7F7F;
    func_0044E528(&D_00222C10, 0x42, 0x800000006ALL, 0);
    tex = func_004495D8(0x42, 1);
    func_0044A728(0, 0, (s32)(D_00206AC0.width * 0.5f), (s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(D_00206AC0.width, 0, -(s32)(D_00206AC0.width * 0.5f), (s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(0, D_00206AC0.height, (s32)(D_00206AC0.width * 0.5f), -(s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A728(D_00206AC0.width, D_00206AC0.height, -(s32)(D_00206AC0.width * 0.5f), -(s32)(D_00206AC0.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044E528(&D_00222C10, 0x42, 0x800000006ALL, 0);
    func_0044E528(&D_00222C10, 0x42, 0x8000000054LL, 0);
    func_0044A728(0, 0, D_00206AC0.width, D_00206AC0.height, 10, 8, D_00222980, D_00222984, 0x7F6F6F6F, func_004495D8(D_00222988, 1));
}
