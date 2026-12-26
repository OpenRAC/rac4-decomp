#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

extern s64 dark_cathedral_boss_is_in_death_state(u8 *);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern void moby_motion_update(void *);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 dark_cathedral_boss_part_attach_flags_l05;

/* Advances the counter at +0x6A and runs the moby's per-frame joint, sound and attachment calls,
   unless `dark_cathedral_boss_is_in_death_state` is true or the state is 0xFD or 0xFE. */
void dark_cathedral_boss_update_parts(u8 *moby) {
    u8 *vars;
    u16 count;

    vars = (u8 *)((PalObject *)moby)->data;
    if (dark_cathedral_boss_is_in_death_state(moby) != 0) {
        return;
    }
    if (moby == NULL || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    count = *(u16 *)(moby + 0x6A);
    if (count <= 0xFFFE) {
        *(u16 *)(moby + 0x6A) = count + 1;
    }
    joint_layer_update(moby, vars + 0x4B0, 0, 0.0432f, 0.43200004f);
    moby_motion_update(moby);
    moby_set_far_drawing(moby, 40.0f, -1.0f, 0.0f);
    if (*(void **)(vars + 0x530) != NULL) {
        moby_attach_to_joint(moby, *(void **)(vars + 0x530), 1, dark_cathedral_boss_part_attach_flags_l05);
    }
}
