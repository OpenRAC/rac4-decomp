#include "common.h"

extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern f32 func_L00_005BCE00(f32);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_005BC348(void *, s32, s32, s32, f32, f32, f32);
extern void func_L00_005DE048(void *, s32, void *);
extern void func_L01_003EC1F0(void *);
f32 D_00220E54 = 0.0f;

// Pulses the global level, places three markers on the object's rings and draws them.
void func_L01_003EBCF0(u8 *arg0) {
    u8 *obj;
    u8 *s0;
    f32 t;
    f32 a;
    f32 b;
    f32 c;
    u32 s2;
    u32 s3;
    u32 s4;

    obj = *(u8 **)(arg0 + 0xAC);
    D_00220E54 = func_L00_005BCFE8(D_00220E54, 0.125f);
    s0 = obj + 0x50;
    func_L00_005DE048(arg0, 1, s0);
    t = (func_L00_005BCE00(D_00220E54) + 1.0f) * 0.5f;
    a = t * 0.125f + 0.125f;
    b = t * 0.0625f + 0.0625f;
    c = t * 0.19999999f + 0.15f;
    s2 = func_L00_005BD140(0x2F007F00, 0x3F007F00, t);
    s3 = func_L00_005BD140(0x2F7F7F7F, 0x5F7F7F7F, t);
    s4 = func_L00_005BD140(0x10208040, 0x10208040, t);
    func_L01_003EC1F0(arg0);
    func_L00_005BC348(s0, 0x31, s2, 1, a, 0.125f, 0.0f);
    func_L00_005BC348(s0, 0x31, s3, 1, b, 0.12399999797f, 0.0f);
    func_L00_005BC348(s0, 0xB, s4, 1, c, 0.12300000340f, 0.0f);
}
