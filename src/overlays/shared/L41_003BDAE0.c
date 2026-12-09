#include "common.h"

extern f32 func_L00_005BD0D0(f32, f32);
extern void func_L00_005EA180(void *, s32, f32, f32);
extern void func_L00_005EA200(void *, void *, f32, f32, f32, f32, s32);

// Aim the two timed moves on arg0 from the linked object's angles and its target flags.
void func_L41_003BDAE0(u8 *arg0) {
    u8 *obj;
    u8 *s1;
    u8 *s0;
    f32 f2;
    f32 r;

    obj = *(u8 **)(arg0 + 0xAC);
    s1 = *(u8 **)(obj + 0x268);
    if (!(*(s32 *)(s1 + 0x2D8) & 2)) {
        s0 = *(u8 **)(s1 + 0x2B8);
        if (s0 != 0 && *(u8 *)(s0 + 0x266D) == 0 && (*(s32 *)(*(u8 **)(s0 + 0x2F28) + 0x14) & 4)) {
            r = func_L00_005BD0D0(*(f32 *)(arg0 + 0xF8), *(f32 *)(s1 + 0x228));
            f2 = 10.0f;
            if (r > 0.7853982f) {
                f2 = 120.0f;
            }
            func_L00_005EA180(arg0 + 0xF8, 0, *(f32 *)(s0 + 0x3A58), f2 * 0.017453292f * 0.016666668f);
        } else {
            r = func_L00_005BD0D0(*(f32 *)(arg0 + 0xF8), *(f32 *)(s1 + 0x228));
            f2 = 10.0f;
            if (r > 0.7853982f) {
                f2 = 120.0f;
            }
            func_L00_005EA180(arg0 + 0xF8, 0, *(f32 *)(s1 + 0x228), f2 * 0.017453292f * 0.016666668f);
        }
        if (!(*(s32 *)(s1 + 0x2D8) & 2)) {
            return;
        }
    }
    func_L00_005EA200(arg0 + 0xF0, obj + 0x244, *(f32 *)(s1 + 0x220), 0.008f, 0.1f, 4.16666698f, 0);
    func_L00_005EA200(arg0 + 0xF8, obj + 0x240, *(f32 *)(s1 + 0x228), 0.008f, 0.1f, 4.16666698f, 0);
}
