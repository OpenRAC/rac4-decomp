/* Not matching yet: BYTES 45/208 (tools/try_func.py func_00161168 --diff). Not part of the build. */
#include "common.h"

extern void func_0011A518(void *p, s32 a, s32 b);
extern u8 D_0021E018[];

typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[0x10];
    u8 f12;
    u8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 pad17[1];
    s32 f18;
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[1];
    u8 f23;
    u8 f24;
    u8 pad25[0x1F];
    u8 f44;
    u8 pad45[0x1F];
    u8 f64;
    u8 pad65[0x1F];
    u8 f84;
    u8 pad85[0x1F];
    s32 fA4;
    u8 fA8;
    u8 padA9[0x13];
    s32 fBC;
    u8 padC0[4];
    s32 fC4;
    u8 padC8[0xA0];
    u8 f168;
    u8 pad169[0x11];
    s16 f17A;
    s16 f17C;
    s16 f17E;
    s16 f180;
    u8 pad182[6];
} Blob;

extern Blob D_00173A30;

s32 func_00161168(s16 arg0, s16 arg1, s32 arg2) {
    u8 b;
    func_0011A518(&D_00173A30, 0, 0x188);
    b = D_0021E018[0];
    D_00173A30.f1 = b;
    D_00173A30.f23 = arg2;
    D_00173A30.f17A = arg0;
    D_00173A30.f17C = arg1;
    D_00173A30.fBC = -1;
    D_00173A30.f180 = 0;
    D_00173A30.f12 = 0;
    D_00173A30.f13 = 0;
    D_00173A30.f14 = 0;
    D_00173A30.f15 = 0;
    D_00173A30.f16 = 0;
    D_00173A30.f20 = 0;
    D_00173A30.f21 = 0;
    D_00173A30.f18 = 0;
    D_00173A30.f1C = 0;
    D_00173A30.f24 = 0;
    D_00173A30.f44 = 0;
    D_00173A30.f64 = 0;
    D_00173A30.f84 = 0;
    D_00173A30.fA4 = -1;
    D_00173A30.fA8 = 0;
    D_00173A30.fC4 = 0;
    D_00173A30.f168 = 0;
    D_00173A30.f17E = 0;
    return 1;
}
