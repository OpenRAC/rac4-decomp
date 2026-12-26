#include "common.h"
#include "names/levels.h"
extern void moby_launch_forward(void *, f32, f32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
/* Action handler: sets two motion values at the start and updates each frame. */
s32 func_L01_004C3B48(void *moby, s32 event) {
    switch (event) {
 case 0: moby_launch_forward(moby, -0.050000004f, 0.016666668f); break;
 case 1: moby_jump_sync_anim(moby, 0.0f, 3.0f, 14.0f); break;
 case 2: break;
 }
 return 1;
}
