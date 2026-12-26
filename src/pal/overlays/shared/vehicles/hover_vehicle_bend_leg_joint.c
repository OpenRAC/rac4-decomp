/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x3F0];
    f32 wanted_joint_angles[4];
    f32 last_joint_angles[4];
    u8 pad410[0x430 - 0x410];
    vu0_q joint_turn;
} HoverVehicleVars;

/* Bends one joint of a leg towards its wanted angle when that has changed. */
void hover_vehicle_bend_leg_joint(HoverVehicleVars *vars, s32 index) {
    f32 *lasts = vars->last_joint_angles;
    f32 *last = lasts + index;
    f32 angle = vars->wanted_joint_angles[index];
    vu0_q word;
    s32 joint;

    if (fabs_asm(angle - *last) < 0.0005f) {
        return;
    }
    joint = 0;
    if (0.20000002f < *last - angle) {
        angle = *last - 0.20000002f;
    }
    if (index != 0) {
        joint = index == 1;
    }
    *last = angle;
    ((HoverVehicleVars *)((u8 *)vars + joint * 0x40))->joint_turn = vu0_axis_turn(1, -(angle * 0.6f) * 0.5f, word);
    vu0_axis_done(word);
}
