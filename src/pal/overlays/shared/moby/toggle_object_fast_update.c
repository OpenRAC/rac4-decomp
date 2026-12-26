#include "common.h"
#include "names/pal/levels.h"

extern void toggle_object_fast_start(u8 *);
extern void toggle_object_fast_move_parts(u8 *);
extern void func_00474368(u8 *, s32, s32);

// State machine on the object's state: runs between 1 and 4 by the byte at +0xC of its +0xAC
// block, moving the float at +8 by 0.036 a frame towards 1 or 0 in states 2 and 4.
void toggle_object_fast_update(u8 *moby) {
    u8 *vars;

    if (moby[0x20] == 0) {
        toggle_object_fast_start(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        if (vars[0xC] == 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        if (vars[0xC] == 1) {
            func_00474368(moby, 4, -1);
            break;
        }
        *(f32 *)(vars + 8) += 0.036000002f;
        if (*(f32 *)(vars + 8) >= 1.0f) {
            *(f32 *)(vars + 8) = 1.0f;
            func_00474368(moby, 3, -1);
        }
        toggle_object_fast_move_parts(moby);
        break;
    case 3:
        if (vars[0xC] == 1) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (vars[0xC] == 0) {
            func_00474368(moby, 2, -1);
            break;
        }
        *(f32 *)(vars + 8) -= 0.036000002f;
        if (*(f32 *)(vars + 8) <= 0.0f) {
            *(f32 *)(vars + 8) = 0.0f;
            func_00474368(moby, 1, -1);
        }
        toggle_object_fast_move_parts(moby);
        break;
    }
}
