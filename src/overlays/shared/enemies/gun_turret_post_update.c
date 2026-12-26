#include "common.h"

#include "vu0.h"
#include "names/levels.h"
extern void func_005A85F8(void *, s32, s32);
extern void func_L00_005EB750(void *, s32);
extern void func_L00_005FACC8(void *);
extern void joint_layer_update(void *, void *, s32, f32, f32);

/* Outside states 7 and 9, runs the moby's per-frame updates and moves its companion moby to its
   position. */
void gun_turret_post_update(u8 *moby) {
    u8 state;
    u8 *vars;
    u8 *companion;

    state = moby[0x20];
    if (state != 9 && state != 7) {
        vars = *(u8 **)(moby + 0xAC);
        func_L00_005EB750(moby, 0);
        if ((moby[0x34] ^ 1) & 1) {
            func_005A85F8(moby, 5, -1);
        }
        companion = *(u8 **)(vars + 0x2C0);
        if (companion != 0) {
            *(vu0_q *)(companion + 0x10) = *(vu0_q *)(moby + 0x10);
        }
        joint_layer_update(moby, vars + 0x340, 1, 0.03f, 0.3f);
        func_L00_005FACC8(moby);
    }
}
