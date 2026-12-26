#include "common.h"
#include "names/levels.h"

extern void moby_unit_enable(u8 *obj);
extern s32 func_L00_005FE300(void *, s32);
extern void func_L01_004C7C00(void *arg0);
extern void func_L01_004C8908(u8 *object);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);

typedef int u128 __attribute__((mode(TI)));

// Object start: clears the two timers at +0x8A4/+0x8A8, copies the quadword at +0x10 to +0x540, sets +0x8A0 to 1.0, then enters state 6 or 1.
void drone_reset(u8 *arg0) {
    u8 *temp_s0;
    u128 tmp;

    temp_s0 = *(u8 **)(arg0 + 0xAC);
    moby_unit_enable(arg0);
    func_L01_004C7C00(arg0);
    func_L00_005FE300(arg0, 0);
    tmp = *(u128 *)(arg0 + 0x10);
    *(s32 *)(temp_s0 + 0x8A4) = 0;
    *(s32 *)(temp_s0 + 0x8A8) = 0;
    *(u128 *)(temp_s0 + 0x540) = tmp;
    *(f32 *)(temp_s0 + 0x8A0) = 1.0f;
    func_L01_004C8908(arg0);
    *(s32 *)(temp_s0 + 0x8AC) = -1;
    if (temp_s0[0x592] == 0 && *(s32 *)(temp_s0 + 0x418) >= 0) {
        moby_set_state_level(arg0, 6, 1);
        return;
    }
    moby_set_state_level(arg0, 1, 0);
}
