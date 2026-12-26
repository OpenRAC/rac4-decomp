#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 func_L00_005BCEC8(f32, f32);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
void func_L00_005EA368(void *, f32, void *, f32, f32, f32, s32);
f32 node_vehicle_yaw_offset_degrees = 0;

/* Turns the moby's yaw toward its target with a damped step; classes 0x20C7 and 0x2107 add an
   angle offset given in degrees. */
void node_vehicle_turn_to_target(void *moby) {
    u8 *pvars;
    vu0_q target_position;
    vu0_q position;
    f32 yaw;
    f32 offset;
    s16 class_id;

    pvars = *(u8 **)((u8 *)moby + 0xAC);
    if (*(void **)(pvars + 0x20C) != NULL) {
        target_position = *(vu0_q *)(*(u8 **)(pvars + 0x20C) + 0x10);
        position = *(vu0_q *)((u8 *)moby + 0x10);
        yaw = func_L00_005BCEC8(vec_x(target_position) - vec_x(position), vec_y(target_position) - vec_y(position));
        class_id = *(s16 *)((u8 *)moby + 0xBC);
        if (class_id == 0x20C7 || class_id == 0x2107) {
            offset = node_vehicle_yaw_offset_degrees * 0.017453292f;
        } else {
            offset = 0.0f;
        }
        yaw = func_L00_005BCFE8(yaw, offset);
        func_L00_005EA368((u8 *)moby + 0xF8, yaw, pvars + 0x22C, 0.0034906587f, 0.0034906587f, 0.20943953f, 0);
    }
}
