#include "common.h"
#include "names/pal/levels.h"

extern void jointed_arm_init(u8 *);
extern void jointed_arm_bend(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern void jointed_arm_update_sound(u8 *);

// State machine on the object's state: runs between 1 and 4 by the byte at +0x88 of its +0xAC
// block, moving the float at +0x80 by 0.012 a frame towards 1 or 0, then calls
// `jointed_arm_update_sound`.
void jointed_arm_update(u8 *arg0) {
    u8 *vars;

    if (arg0[0x20] == 0) {
        jointed_arm_init(arg0);
    }
    vars = *(u8 **)(arg0 + 0xAC);
    switch (arg0[0x20]) {
    case 1:
        if (vars[0x88] == 0) {
            func_00474368(arg0, 2, -1);
        }
        break;
    case 2:
        if (vars[0x88] == 1) {
            func_00474368(arg0, 4, -1);
            break;
        }
        *(f32 *)(vars + 0x80) += 0.012f;
        if (*(f32 *)(vars + 0x80) >= 1.0f) {
            *(f32 *)(vars + 0x80) = 1.0f;
            func_00474368(arg0, 3, -1);
        }
        jointed_arm_bend(arg0);
        break;
    case 3:
        if (vars[0x88] == 1) {
            func_00474368(arg0, 4, -1);
        }
        break;
    case 4:
        if (vars[0x88] == 0) {
            func_00474368(arg0, 2, -1);
            break;
        }
        *(f32 *)(vars + 0x80) -= 0.012f;
        if (*(f32 *)(vars + 0x80) <= 0.0f) {
            *(f32 *)(vars + 0x80) = 0.0f;
            func_00474368(arg0, 1, -1);
        }
        jointed_arm_bend(arg0);
        break;
    }
    jointed_arm_update_sound(arg0);
}
