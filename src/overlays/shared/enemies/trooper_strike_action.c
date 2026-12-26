#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern f32 func_L00_005DD730(void *arg0);
extern f32 func_L00_005E6118(f32, f32);
extern void func_L00_005F69F0(void *, u128, f32);
extern void func_L00_005F6AE0(void *, f32, s32, void *, s32, s32, s32);
extern void func_L00_005F6C28(void *, int, int);
extern int ball_damage_pushed_at_joint(float x, float y, float z, void *object, int bone, int mode, int first, int second, int third);
extern s32 trooper_strike_hold_action(void *object, s32 event);

/* Action handler for the attack: moves towards the goal, deals damage between animation frames
   11 and 13 and ends the action from frame 19. */
// Per-state update for an object: state 0 stores a timer, 1 runs the timed checks, 4 registers a handler; returns 1.
s32 trooper_strike_action(void *moby, s32 event) {
    u8 *pvars;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    switch (event) {
    case 0:
        *(f32 *)(pvars + 0x498) = func_L00_005E6118(1.70000005f, 1.70000005f);
        break;
    case 1:
        func_L00_005F69F0(moby, *(u128 *)(pvars + 0x500), *(f32 *)(pvars + 0x498) * 0.0166666675f);
        if (func_L00_005DD730(moby) >= 11.0f && func_L00_005DD730(moby) <= 13.0f) {
            ball_damage_pushed_at_joint(1.0f, (f32)pvars[0x352], 2.0f, moby, 2, 0x801, 0, 1, 0);
        }
        if (func_L00_005DD730(moby) >= 19.0f) {
            func_L00_005F6C28(moby, pvars[0x123], 0);
        }
        break;
    case 4:
        func_L00_005F6AE0(moby, 0.0f, 0xC, (void *)trooper_strike_hold_action, 0, 0, 0);
        break;
    }
    return 1;
}
