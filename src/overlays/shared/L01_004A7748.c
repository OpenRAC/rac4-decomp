#include "common.h"

extern void *func_L00_005F2FB8(void);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L01_004A70D8(u8 *a0, s32 n, ...);
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 D_24AD20[];
extern s16 D_24AD4C[];
extern s32 D_0021DDB8;

/* Picks a slot for the object's state from one of two random choices, then sets two fields and calls the setup. */
void func_L01_004A7748(u8 *arg0) {
    s16 var_a2;
    s16 var_v0;
    u8 temp_v1;
    u8 *temp_s0;
    u8 *temp_s2;

    temp_s0 = *(u8 **)(arg0 + 0xAC);
    temp_s2 = func_L00_005F2FB8();
    if (temp_s0[0x688] == 0 && arg0[0x20] != 0x18 && arg0[0x69] != 5 &&
        (D_0021DDB8 - *(s32 *)(temp_s2 + 0x44)) >= 0x1C20 && D_24AD20[0] != 1 &&
        D_24AD4C[0] <= 0 && func_L00_005E60A0(8) == 0) {
        temp_v1 = temp_s0[0x679];
        var_a2 = -1;
        if (temp_v1 == 1) {
            var_v0 = func_L01_004A70D8(temp_s0 + 0x694, 2, 0x2A8B, 0x2A8C);
            var_a2 = var_v0;
        } else if (temp_v1 == 2) {
            var_v0 = func_L01_004A70D8(temp_s0 + 0x694, 1, 0x2A90);
            var_a2 = var_v0;
        }
        if (var_a2 >= 0) {
            *(s32 *)(temp_s2 + 0x18) = D_0021DDB8;
            *(s32 *)(temp_s0 + 0x6D4) = (s32)var_a2;
            *(s32 *)(temp_s2 + 0x44) = D_0021DDB8;
            func_L00_005C9638((s32)var_a2, -1, 3, arg0, 0.0f, 1.0f, 0.0f, 64.0f);
        }
    }
}
