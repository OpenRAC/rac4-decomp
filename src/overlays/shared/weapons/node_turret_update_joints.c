#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005BD030(f32, f32);
extern void joint_layer_update(void *, void *, s32, f32, f32);

/* Blend the object's rate fields into two lane records and scale a third. */
void node_turret_update_joints(void *arg0, void *arg1) {
    f32 lo = 0.01f;
    f32 hi = 0.2f;
    *(f32 *)((u8 *)arg1 + 0x1D8) = func_L00_005BD030(*(f32 *)((u8 *)arg1 + 0x300), *(f32 *)((u8 *)arg0 + 0xF8));
    joint_layer_update(arg0, (u8 *)arg1 + 0x170, 0, 0.03f, 0.3f);
    *(f32 *)((u8 *)arg1 + 0x250) = *(f32 *)((u8 *)arg1 + 0x304);
    joint_layer_update(arg0, (u8 *)arg1 + 0x1F0, 2, lo, hi);
    if (*(s32 *)((u8 *)arg1 + 0x348) != 0) {
        *(f32 *)((u8 *)arg1 + 0x2D0) = *(f32 *)((u8 *)arg1 + 0x304) * 0.35f;
        joint_layer_update(arg0, (u8 *)arg1 + 0x270, 3, lo, hi);
    }
}
