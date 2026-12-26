/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern void *func_L00_005BD3C0(s16);
extern void func_L00_0066AA58(void *, void *, s32);
extern void func_L00_0066CD78(s32);
extern void trigger_relay_clear_done(u8 *a0);
extern void joint_set_turn_between_angles(void *, u128, void *, void *);
extern u128 zero_vector_short[];

/* Takes the height and angle values from the vars, then runs the motor sound and joint updates:
   state 3 or a large change keeps sound type 3 or 4 going, otherwise it stops. */
void turret_update_motion(u8 *moby) {
    u128 old_block;
    u8 *vars;
    void *sound;
    f32 joint_angle;

    vars = *(u8 **)(moby + 0xAC);
    old_block = *(u128 *)(moby + 0xF0);
    *(f32 *)(moby + 0xF8) = *(f32 *)(vars + 0x2C0);
    joint_angle = *(f32 *)(vars + 0x2E0);
    *(f32 *)(vars + 0x260) = joint_angle;
    *(f32 *)(vars + 0x1B8) = joint_angle;
    *(f32 *)(vars + 0x238) = joint_angle;
    if (moby[0x20] != 3) {
        trigger_relay_clear_done(moby);
        if (moby[0x20] != 3) {
            goto cmp;
        }
    }
block_4:
    func_L00_0066AA58(vars + 0x274, moby, 3);
    goto tail;
cmp:
    if (__builtin_fabsf(*(f32 *)(moby + 0xF8) - *(f32 *)((u8 *)&old_block + 8)) > 0.001f) {
        func_L00_0066AA58(vars + 0x274, moby, 4);
        goto tail;
    }
    sound = func_L00_005BD3C0(*(s16 *)(vars + 0x274));
    if (sound != NULL && moby == *(void **)((u8 *)sound + 0x1C) && *(u8 *)((u8 *)sound + 0x10) != 0) {
        func_L00_0066CD78(*(s32 *)(vars + 0x274));
        *(s32 *)(vars + 0x274) = -1;
    }
tail:
    joint_set_turn_between_angles(vars + 0x50, zero_vector_short[0], &old_block, moby + 0xF0);
}
