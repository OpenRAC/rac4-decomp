#include "common.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));

extern s32 func_00469678(void *);
extern s32 func_004697A0(void *);
extern s32 func_005AF4B8(void *);
extern void func_005A85F8(void *, s32, s32);
extern void func_L00_005EB750(void *, s32);
extern void frame_queue_push(void *);
extern void jumping_bot_respawn(void *);
extern void jumping_bot_start_nav_link_action(void *);
extern void jumping_bot_start_spawn_effect(void *);
extern void moby_set_state_level(void *, s32, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void target_list_update(void *);
extern void moby_handle_hit(void *);

/* Does the bot's per-frame work before the mode switch. In mode 8, state 27 it only checks for a
   reset; otherwise it updates the moby, records the home position once and clears a flag. */
void jumping_bot_update_common(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (func_004697A0(moby) != 0) {
        if (vars[0x458] == 0 || vars[0x45A] == 0) return;
        if (func_00469678(moby) == 0) return;
        jumping_bot_respawn(moby);
        jumping_bot_start_spawn_effect(moby);
        return;
    }
    moby_handle_hit(moby);
    func_L00_005EB750(moby, 0);
    if ((u8)(*(u8 *)((u8 *)moby + 0x69) - 6) >= 2) {
        if (func_005AF4B8(moby) != 0) moby_set_state_level(moby, 0x19, 6);
    }
    func_005A85F8(moby, 5, -1);
    jumping_bot_start_nav_link_action(moby);
    target_list_update(moby);
    frame_queue_push(moby);
    moby_set_far_drawing(moby, 32.0f, -1.0f, 0.0f);
    vars[0x482] = 0;
    if (vars[0x503] == 0 && *(s32 *)(vars + 0x140) != 0) {
        u128 position = *(u128 *)((u8 *)moby + 0x10);
        vars[0x503] = 1;
        *(u128 *)(vars + 0x490) = position;
    }
}
