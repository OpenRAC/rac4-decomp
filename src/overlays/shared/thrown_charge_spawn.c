#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32 arg0, s32 arg1);
extern void func_L00_005E4118(void *);
extern f32 func_L00_005E6118(f32, f32);
extern void thrown_charge_set_state(void *arg0, s32 arg1);

// Allocates a 0xA0-byte object, fills it from the arguments and the float pair, and returns it (NULL on failure).
void *thrown_charge_spawn(s32 owner, u128 *position, u128 *velocity, s32 arg3, s32 arg4, f32 fparg0, f32 fparg1) {
    u8 *moby;
    u8 *temp_v0_2;
    u8 *vars;
    u8 *temp_a1;
    u128 temp_q;
    u128 temp_q2;
    f32 temp_f0;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f23;

    moby = func_L00_005DD000(0x2683, 0xA0);
    if (moby != NULL) {
        temp_q = *position;
        *(s32 *)(moby + 0xB8) = owner;
        *(u128 *)(moby + 0x10) = temp_q;
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0x40;
        moby[0x31] = 1;
        vars = *(u8 **)(moby + 0xAC);
        temp_f22 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        temp_f21 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        temp_f0 = func_L00_005E6118(-3.1415927f, 3.1415927f);
        *(f32 *)(moby + 0xF0) = temp_f22;
        temp_v0_2 = moby + 0xF0;
        *(f32 *)(temp_v0_2 + 8) = temp_f0;
        *(f32 *)(temp_v0_2 + 4) = temp_f21;
        temp_f23 = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.9f;
        *(u16 *)(moby + 0x34) |= 0x20;
        *(f32 *)(moby + 0x70) = temp_f23;
        func_L00_005E4118(moby);
        thrown_charge_set_state(moby, 0);
        temp_q2 = *velocity;
        *(s32 *)(vars + 0x70) = arg3 ^ 1;
        *(u128 *)(vars + 0x60) = temp_q2;
        if (fparg0 <= 0.0f) {
            *(f32 *)(vars + 0x74) = 0.0033333334f;
        } else {
            *(f32 *)(vars + 0x74) = fparg0;
        }
        temp_a1 = vars + 0x50;
        *(s32 *)(vars + 0x78) = 0x96;
        *(u8 **)(vars + 0x34) = temp_a1;
        *(s32 *)(vars + 0x7C) = owner;
        *(u32 *)(temp_a1 + 4) = 0xFF4080FF;
        *(s32 *)(*(u8 **)(vars + 0x34) + 8) = -0x7FC0;
        *(s32 *)(vars + 0x90) = arg4;
        *(f32 *)(vars + 0x8C) = fparg1;
        *(s32 *)(vars + 0x80) = 0;
        *(s32 *)(vars + 0x88) = 0;
        *(s32 *)(vars + 0x98) = 0;
    }
    return moby;
}
