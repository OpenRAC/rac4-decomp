#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005BC980(void *p);
extern void int_move_toward(void *, s32, s32);
extern void control_boss_update_parts(void *);
extern void control_boss_closeup_camera(void *);
extern void control_boss_shell_draw();
extern void control_boss_fly(u8 *);
extern s32 enemy_list_prune(u8 *);
extern s32 group_prune_fallen(u8 *);
extern s32 moby_group_count_path_active(u8 *);

extern s32 D_222418;

s32 control_boss_fight_frames = 0;

// Set up the object's state: reset the timer, cache three lookups, start the sound and the callback.
void control_boss_update_common(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);

    func_L00_005BC980(vars + 0x1D0);
    control_boss_fly(arg0);
    *(s32 *)(vars + 0x394) = enemy_list_prune(arg0);
    *(s32 *)(vars + 0x3A4) = group_prune_fallen(arg0);
    *(s32 *)(vars + 0x3F0) = moby_group_count_path_active(arg0);
    if (arg0[0x20] != 0) {
        int_move_toward(&control_boss_fight_frames, 0x34BC0, 1);
    }
    if (*(f32 *)(vars + 0x260) > 0.0f) {
        func_L00_005B0038(&D_222418, control_boss_shell_draw, (s32)arg0);
    }
    control_boss_update_parts(arg0);
    control_boss_closeup_camera(arg0);
}
