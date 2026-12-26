#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005AC7C0(void);
extern void func_L00_005B0038(void *, void *, s32);
extern f32 func_L00_005BCE00(f32);
extern f32 func_L00_005BCE18(f32);
extern s32 draw_callbacks_short[];
extern s32 D_23F674[];
extern f32 D_23FEF0[];
extern void scene_camera_glow_square_draw(void);

/* If D_23F674 has reached 0xCA9, register the L01_0052BC30 callback over `draw_callbacks_short` and store the ratio of two evaluations of 0.225 there. */
void scene_queue_camera_glow_late(void) {
    f32 a;
    void (*cb)(void);

    if (D_23F674[0] >= 0xCA9) {
        cb = scene_camera_glow_square_draw;
        func_L00_005B0038(draw_callbacks_short, cb, 0);
        a = func_L00_005BCE18(0.225f);
        D_23FEF0[0] = a / func_L00_005BCE00(0.225f);
        func_L00_005AC7C0();
    }
}
