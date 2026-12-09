#include "common.h"

extern s64 func_L00_006CB920(u8 *p);
extern s32 func_L00_007021D8(s32 a0, s32 a1);
void func_0061E468(s32 a0, s32 a1);
s32 func_0061E488(s32 a0);
s32 func_007021F8(s32 a0, void *a1);
f32 func_L00_005BD0D0(f32 a0, f32 a1);
s32 func_L00_006CBA30(void *a0, s32 a1, s32 a2, void *a3);
void func_L00_007021B8(s32 a0, s32 a1, void *a2);

typedef s32 (*VFn)(u8 *);

/* Retargets the object at arg0 when its state allows, calling back through its vtable. */
void func_L00_006B6B10(u8 *arg0)
{
    s64 buf[10];
    s32 s2;
    s32 s3;
    s32 s4;
    s32 s5;
    s32 v;
    s32 v1;
    u8 *s1;
    u8 *a1;

    if (arg0 != 0 && *(s32 *)(arg0 + 0x2318) == 0xB) {
        s2 = *(s32 *)(arg0 + 0x26E4);
        s1 = *(u8 **)(arg0 + 0x2EC);
        s3 = func_L00_006CBA30(arg0, 0, 1, buf);
        if (s1 != 0 && *(s16 *)(s1 + 0xBC) == 0x206B
            && func_L00_005BD0D0(*(f32 *)(arg0 + 0xB8), *(f32 *)(s1 + 0xF8)) < 0.7853982f) {
            s5 = 0;
            if (((s64 (*)(u8 *, s32))func_L00_006CB920)(arg0, 0) != 0) {
                s5 = *(s32 *)(arg0 + 0x2310) >= 0x17;
            }
            s4 = 0;
            if (s3 == 8 || s3 == 4) {
                s4 = 1;
            }
            v = func_007021F8(s2, s1);
            if (s5 != 0 || s4 != 0) {
                if (v == 0) {
                    func_L00_007021B8(s2, *(s32 *)(arg0 + 0x22F0), s1);
                    func_0061E468(((VFn)*(s32 *)(*(s32 *)(arg0 + 0x14) + 0x4C))(arg0), 1);
                    *(u8 **)(arg0 + 0x2F54) = s1;
                }
                *(u8 *)(arg0 + 0x265A) = 1;
                return;
            }
            if (v != 0) {
                v1 = *(s32 *)(arg0 + 0x25CC);
                if (v1 != 0x23) {
                    if (v1 != 0x24) {
                        func_L00_007021D8(s2, s1);
                        func_0061E468(((VFn)*(s32 *)(*(s32 *)(arg0 + 0x14) + 0x4C))(arg0), 0);
                    }
                }
            }
        } else {
            a1 = *(u8 **)(arg0 + 0x2F54);
            if (a1 != 0 && func_007021F8(s2, a1) != 0) {
                v1 = *(s32 *)(arg0 + 0x25CC);
                if (v1 != 0x23) {
                    if (v1 != 0x24) {
                        func_L00_007021D8(s2, *(s32 *)(arg0 + 0x2F54));
                        func_0061E468(((VFn)*(s32 *)(*(s32 *)(arg0 + 0x14) + 0x4C))(arg0), 0);
                        *(u8 **)(arg0 + 0x2F54) = 0;
                        return;
                    }
                }
            }
            if (func_0061E488(((VFn)*(s32 *)(*(s32 *)(arg0 + 0x14) + 0x4C))(arg0)) != 0) {
                func_0061E468(((VFn)*(s32 *)(*(s32 *)(arg0 + 0x14) + 0x4C))(arg0), 0);
            }
        }
    }
}
