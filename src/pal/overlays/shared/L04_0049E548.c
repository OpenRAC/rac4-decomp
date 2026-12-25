/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x3F0];
    f32 f3F0[4];
    f32 f400[4];
    u8 pad410[0x430 - 0x410];
    vu0_q f430;
} Vars;

/* Bends one joint of a hind leg towards its wanted angle when that has changed. */
void func_L04_0049E548(Vars *vars, s32 index) {
    f32 angle = vars->f3F0[index];
    f32 last = vars->f400[index];
    vu0_q word;
    s32 joint;

    if (fabs_asm(angle - last) < 0.0005f) {
        return;
    }
    if (0.20000002f < last - angle) {
        angle = last - 0.20000002f;
    }
    joint = 3;
    if (index == 2) {
        joint = 2;
    } else if (index != 3) {
        joint = 0;
    }
    vars->f400[index] = angle;
    ((Vars *)((u8 *)vars + joint * 0x40))->f430 = vu0_axis_turn(1, angle * 0.6f * 0.5f, word);
    vu0_axis_done(word);
}
