/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 angle_distance(f32, f32);
extern f32 angle_approach_directed(f32 *, f32, f32, s32);
extern f32 angle_spring_step(f32 *, f32, f32 *, f32, f32, f32, s32);
extern void hoverbike_update_state(u8 *);

static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_dot_xyz(v, v), saved);

    return vu0_read_x(root);
}

/* Moves a driven vehicle's moby towards its driver or its seat, turns it to the vehicle's yaw and,
   when the vehicle is on a received state, snaps to it and springs the rotation; otherwise runs the
   normal drive. */
void winged_vehicle_follow(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *vehicle = *(u8 **)(pvars + 0x170);
    u8 *driver;
    f32 distance;
    f32 pull;
    f32 yaw_difference;
    f32 turn_speed;
    vu0_q offset;

    if (moby[0x67] == 0xB && pvars[0x202] != 0) {
        return;
    }
    if (!(*(s32 *)(vehicle + 0x2D8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2B8);
        if (driver != 0 && driver[0x266D] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2F28) + 0x14) & 4)) {
            vu0_q diff = vu0_sub_xyz(*(vu0_q *)(driver + 0x3A20), *(vu0_q *)(moby + 0x10));

            offset = vu0_copy(diff);
            distance = length_xyz(offset);
            pull = 0.0f;
            if (distance < 1.5f) {
                pull = 1.0f;
            } else if (distance < 3.0f) {
                pull = 1.75f;
            } else if (distance < 5.0f) {
                pull = 2.5f;
            }
            if (0.0f < pull) {
                offset = vu0_scale_xyz(diff, vu0_float_x(pull / 10.0f));
            }
            *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
            yaw_difference = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_difference) {
                turn_speed = 120.0f;
            }
            angle_approach_directed((f32 *)(moby + 0xF8), *(f32 *)(driver + 0x3A58), turn_speed * 0.017453292f * 0.020000001f, 0);
        } else {
            offset = vu0_sub_xyz(*(vu0_q *)(vehicle + 0x210), *(vu0_q *)(moby + 0x10));
            offset = vu0_scale_lit(offset, 0.1f);
            *(vu0_q *)(moby + 0x10) = vu0_add_xyz(*(vu0_q *)(moby + 0x10), offset);
            yaw_difference = angle_distance(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228));
            turn_speed = 10.0f;
            if (0.7853982f < yaw_difference) {
                turn_speed = 120.0f;
            }
            angle_approach_directed((f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228), turn_speed * 0.017453292f * 0.020000001f, 0);
        }
    }
    if (*(s32 *)(vehicle + 0x2D8) & 2) {
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)(vehicle + 0xB0);
        angle_spring_step((f32 *)(moby + 0xF0), *(f32 *)(vehicle + 0x220), (f32 *)(pvars + 0x1C0), 0.115200005f, 0.14400001f, 10.000001f, 0);
        angle_spring_step((f32 *)(moby + 0xF4), *(f32 *)(vehicle + 0x224), (f32 *)(pvars + 0x1C4), 0.115200005f, 0.14400001f, 10.000001f, 0);
        angle_spring_step((f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x228), (f32 *)(pvars + 0x1C8), 0.115200005f, 0.14400001f, 10.000001f, 0);
    } else {
        hoverbike_update_state(moby);
    }
}
