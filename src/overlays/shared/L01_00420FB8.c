#include "common.h"
#include "pal/display_00206AC0.h"
extern Display D_00206A40;

extern s32 D_0021DE6C;
extern s32 D_00222B10;
s32 D_00221100 = 0;
s32 D_00221104 = 0;
s32 D_00221108 = 0;
s32 D_0022110C = 0;
s32 D_00221110 = 0;
s32 D_00221114 = 0;
s32 D_00221118 = 0;
s32 D_0022111C = 0;
s32 D_00221120 = 0;
s32 D_00221124 = 0;
s32 D_00221128 = 0;
s32 D_0022112C = 0;
s32 D_00221130 = 0;
s32 D_00221134 = 0;
s32 D_00221138 = 0;
extern void func_L00_006794C8(void);
extern void func_0044DE80(void *, s32, s64, s32);
extern u64 func_00448F98(s32, s32);
extern void func_0044A080(s32, s32, s32, s32, s32, s32, s32, s32, u64, u64);

void func_L01_00420FB8(s32 arg0, s32 arg1, s32 alpha) {
    u64 tex;
    u64 color;

    func_L00_006794C8();
    if (D_0021DE6C != 0) {
        D_00221138 = -1;
        D_00221130 = 0xEC;
        D_00221134 = 0xF0;
    }
    func_0044DE80(&D_00222B10, 0x47, 0x513F1, 0);
    func_0044DE80(&D_00222B10, 0x42, D_00221108 | ((s64)D_0022110C << 2) | ((s64)D_00221110 << 4) | ((s64)D_00221114 << 6) | 0x8000000000LL, 0);
    tex = func_00448F98(D_00221100, 1);
    color = (alpha << 24) | 0x7F7F7F;
    func_0044A080(0, 0, (s32)(D_00206A40.width * 0.5f), (s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(D_00206A40.width, 0, -(s32)(D_00206A40.width * 0.5f), (s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(0, D_00206A40.height, (s32)(D_00206A40.width * 0.5f), -(s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044A080(D_00206A40.width, D_00206A40.height, -(s32)(D_00206A40.width * 0.5f), -(s32)(D_00206A40.height * 0.5f), 0, 0, 0xFF, 0xFF, color, tex);
    func_0044DE80(&D_00222B10, 0x42, D_00221108 | ((s64)D_0022110C << 2) | ((s64)D_00221110 << 4) | ((s64)D_00221114 << 6) | 0x8000000000LL, 0);
    func_0044DE80(&D_00222B10, 0x42, D_00221118 | ((s64)D_0022111C << 2) | ((s64)D_00221120 << 4) | ((s64)D_00221124 << 6) | 0x8000000000LL, 0);
    func_0044A080(0, 0, D_00206A40.width, D_00206A40.height, D_00221128, D_0022112C, D_00221130, D_00221134, D_00221104, func_00448F98(D_00221138, 1));
}
