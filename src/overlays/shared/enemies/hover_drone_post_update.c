#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005FC990(void *);
extern s64 hover_drone_is_destroyed(u8 *object);
extern s32 draw_callback_queue_add(s32 a, s32 b, s32 c);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void hover_drone_paint_tactical_map(void);

// When `hover_drone_is_destroyed` says no, runs two sub-object updates, toggles bit 0x100 of the 0x54 word
// around the 0x11 state, and starts `hover_drone_paint_tactical_map` when the 0x482 byte is clear.
void hover_drone_post_update(u8 *arg0) {
    u8 *temp_s0;
    s32 st;

    if (hover_drone_is_destroyed(arg0) == 0) {
        temp_s0 = *(u8 **)(arg0 + 0xAC);
        st = 0x11;
        joint_layer_update(arg0, temp_s0 + 0x490, 1, 0.03f, 0.3f);
        joint_layer_update(arg0, temp_s0 + 0x510, 2, 0.03f, 0.3f);
        if (arg0[0x20] == st) {
            *(s32 *)(temp_s0 + 0x54) = *(s32 *)(temp_s0 + 0x54) & ~0x100;
        }
        func_L00_005FC990(arg0);
        if (arg0[0x20] == st) {
            *(s32 *)(temp_s0 + 0x54) = *(s32 *)(temp_s0 + 0x54) | 0x100;
        }
        if (temp_s0[0x482] == 0) {
            draw_callback_queue_add((s32)hover_drone_paint_tactical_map, (s32)arg0, 0);
        }
    }
}
