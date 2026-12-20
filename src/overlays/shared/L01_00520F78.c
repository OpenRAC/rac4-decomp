#include "common.h"
#include "pal/display_00206AC0.h"
extern Display D_00206A40;

extern s32 D_0021DE6C;
extern s32 D_00222B10;
s32 D_002228D0 = 0;
s32 D_002228D4 = 0;
s32 D_002228D8 = 0;
extern void func_L00_006794C8(void);
extern void func_0044DE80(void *, s32, s64, s32);
extern u64 func_00448F98(s32, s32);
extern void func_0044A080(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

void func_L01_00520F78(void) {
    u64 tex;
    u64 color;

    func_L00_006794C8();
    if (D_0021DE6C != 0) {
        D_002228D8 = -1;
        D_002228D0 = 0xEC;
        D_002228D4 = 0xF0;
    }
    func_0044DE80(&D_00222B10, 0x47, 0x513F1, 0);
    color = 0x647F7F7F;
    func_0044DE80(&D_00222B10, 0x42, 0x800000006ALL, 0);
    tex = func_00448F98(0x42, 1);
    func_0044A080(0, 0, (s32)(D_00206A40.width * 0.5f), (s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(D_00206A40.width, 0, -(s32)(D_00206A40.width * 0.5f), (s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(0, D_00206A40.height, (s32)(D_00206A40.width * 0.5f), -(s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(D_00206A40.width, D_00206A40.height, -(s32)(D_00206A40.width * 0.5f), -(s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044DE80(&D_00222B10, 0x42, 0x800000006ALL, 0);
    func_0044DE80(&D_00222B10, 0x42, 0x8000000054LL, 0);
    func_0044A080(0, 0, D_00206A40.width, D_00206A40.height, 10, 8, D_002228D0, D_002228D4, 0x7F6F6F6F, func_00448F98(D_002228D8, 1));
}
