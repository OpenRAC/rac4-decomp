#include "common.h"
#include "names/levels.h"

extern void camera_arm_smooth_length(void);
extern void camera_read_look_stick(s32, void *, f32 *);
extern void camera_arm_apply_look(s32, f32, f32);
extern void func_L00_0058D560(s32);
extern void camera_follow_move(s32);
extern void camera_follow_set_axes(s32);

// Per-actor update sequence; the x/y pair comes from `camera_read_look_stick`.
void func_L00_005903A0(s32 index) {
    f32 x;
    f32 y;
    camera_arm_smooth_length();
    camera_read_look_stick(index, &x, &y);
    camera_arm_apply_look(index, x, y);
    func_L00_0058D560(index);
    camera_follow_move(index);
    camera_follow_set_axes(index);
}
