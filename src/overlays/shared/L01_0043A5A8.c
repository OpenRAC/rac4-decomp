#include "common.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_L00_005BC980(void *p);
extern void func_L00_005F15B8(s32 arg0);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 func_L01_005A1B38(void *p);
extern s32 func_L01_005AE158(void *p);

// Update linked state and copy quadword entry when active.
s32 func_L01_0043A5A8(u8 *arg0) {
    u8 *var_s0;
    s32 var_v0;
    s32 var_off;
    s32 var_p;
    u128 var_v1;

    var_s0 = *(u8 **)(arg0 + 0xAC);
    var_s0[0x48A] = 0;
    if ((u32)(arg0[0x20] - 12) < 2) {
        return 0;
    }
    if (arg0[0x20] == 10) {
        return 0;
    }
    if ((*(u64 *)(arg0 + 0x50) & (0x87F8ULL << 29)) == (0xB000ULL << 20)) {
        arg0[0x55] |= 0x10;
    }
    *(s32 *)(var_s0 + 0x498) = 0;
    if (func_L01_005AE158(arg0) != 0) {
        if (var_s0[0x38E] == 1) {
            func_L00_0066D220(6, 0, arg0);
        }
        if (*(f32 *)(var_s0 + 0x348) <= 0.0f) {
            func_L00_0066D220(0, 0, arg0);
        }
    }
    func_L00_005F15B8((s32)arg0);
    func_L01_005A1B38(arg0);
    if (*(s32 *)(var_s0 + 0x60) != 0) {
        var_v1 = *(u128 *)(var_s0 + 0x50);
        *(s32 *)(var_s0 + 0x498) = 1;
        *(u128 *)(var_s0 + 0x4E0) = var_v1;
    } else {
        var_v0 = *(s32 *)(var_s0 + 0x74);
        if (var_v0 >= 0) {
            var_off = var_v0 << 2;
            var_p = *(s32 *)((var_s0 + var_off) + 0xA0);
            if (var_p != 0) {
                var_v1 = *(u128 *)((u8 *)var_p + 0x10);
                *(s32 *)(var_s0 + 0x498) = 1;
                *(u128 *)(var_s0 + 0x4E0) = var_v1;
            }
        }
    }
    if (*(s32 *)(var_s0 + 0x4B0) < 0) {
        return 1;
    }
    if (func_L00_005BC980(var_s0 + 0x4B0) != 0) {
        var_s0[0x38F] = 0;
        *(s32 *)(var_s0 + 0x4B0) = -1;
    }
    return 1;
}
