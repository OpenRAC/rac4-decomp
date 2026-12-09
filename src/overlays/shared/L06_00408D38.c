#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E4118(void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);

// Spawns object 0x2083 and copies the owner's block and fields into it, links it to the owner's
// +0xAC block, then sets the owner's +0x6E to -1 and flags +0x36.
void func_L06_00408D38(u8 *arg0) {
    u8 *s2;
    u8 *obj;
    u8 *v1;
    u8 b;
    u16 v;

    s2 = *(u8 **)(arg0 + 0xAC);
    obj = func_L00_005DD000(0x2083, 0);
    if (obj != NULL) {
        *(u128 *)(obj + 0x10) = *(u128 *)(arg0 + 0x10);
        *(u16 *)(obj + 0x32) = *(u16 *)(arg0 + 0x32);
        b = *(u8 *)(arg0 + 0x30);
        *(u8 *)(obj + 0x31) = 1;
        *(u8 *)(obj + 0x30) = b;
        v = *(u16 *)(obj + 0x34);
        v = (v & 0xFFFC) | 0x800;
        *(u16 *)(obj + 0x34) = v;
        func_L00_005E4118(obj);
    }
    *(u8 **)(s2 + 0x60) = obj;
    v1 = s2 + 0x50;
    *(f32 *)(v1 + 4) = 6.25f;
    *(s32 *)(v1 + 8) = *(s32 *)(v1 + 8) | 8;
    *(s16 *)(arg0 + 0x6E) = -1;
    *(u16 *)(arg0 + 0x36) = *(u16 *)(arg0 + 0x36) | 0x10;
    func_L01_00591BD8(arg0, 1, -1);
}
