#include "common.h"
#include "names/pal/levels.h"

extern void moby_launch_forward(f32, f32);
extern void moby_jump_sync_anim(f32, f32, f32);

// By arg1: 0 calls `moby_launch_forward`(-0.06, 0.02), 1 calls `moby_jump_sync_anim`(0, 3, 14).
// Returns 1.
s32 func_L01_004C5A30(u8 *arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        moby_launch_forward(-0.060000002f, 0.020000001f);
        break;
    case 1:
        moby_jump_sync_anim(0.0f, 3.0f, 14.0f);
        break;
    case 4:
        break;
    }
    return 1;
}
