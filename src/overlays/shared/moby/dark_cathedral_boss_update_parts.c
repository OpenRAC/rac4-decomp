#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s64 dark_cathedral_boss_is_in_death_state(u8 *object);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern s32 func_L00_005FC990(void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void func_L00_005EEA48(void *, s32, s32, s32);
extern s32 dark_cathedral_boss_part_attach_flags;

/* Advances the counter at +0x6A and runs the moby's per-frame joint, sound and attachment calls,
   unless `dark_cathedral_boss_is_in_death_state` is true or the state is 0xFD or 0xFE. */
void dark_cathedral_boss_update_parts(u8 *moby) {
    u8 *vars;
    u16 frames;
    u8 state;

    vars = *(u8 **)(moby + 0xAC);
    if (dark_cathedral_boss_is_in_death_state(moby) != 0) return;
    if (moby == 0) return;
    state = *(u8 *)(moby + 0x20);
    if (state == 0xFE) return;
    if (state == 0xFD) return;
    frames = *(u16 *)(moby + 0x6A);
    if ((u32)frames <= 0xFFFEU) *(u16 *)(moby + 0x6A) = (u16)(frames + 1);
    joint_layer_update(moby, vars + 0x4B0, 0, 0.0299999993f, 0.300000012f);
    func_L00_005FC990(moby);
    moby_set_far_drawing(moby, 40.0f, -1.0f, 0.0f);
    if (*(s32 *)(vars + 0x530) != 0) func_L00_005EEA48(moby, *(s32 *)(vars + 0x530), 1, dark_cathedral_boss_part_attach_flags);
}
