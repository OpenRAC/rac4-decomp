#include "pal/object_callback.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void control_boss_fly(u8 *);
extern s32 enemy_list_prune(u8 *);
extern s32 group_prune_fallen(u8 *);
extern s32 moby_group_count_path_active(u8 *);
extern f32 int_move_toward(s32 *, s32, s32);
extern void control_boss_shell_draw(void *object);
extern void control_boss_update_parts(u8 *);
extern void control_boss_closeup_camera(u8 *);
extern PalObjectCallbackNode *D_L15_00222518;

s32 D_L15_002221DC = 0;

/* Step the object's timers, record three query results, and nudge the shared counter when active. */
void control_boss_update_common(u8 *obj) {
    u8 *state;

    state = (u8 *)((PalObject *)obj)->data;
    timer_tick_pal(state + 0x1D0);
    control_boss_fly(obj);
    *(s32 *)(state + 0x394) = enemy_list_prune(obj);
    *(s32 *)(state + 0x3A4) = group_prune_fallen(obj);
    *(s32 *)(state + 0x3F0) = moby_group_count_path_active(obj);
    if (obj[0x20] != 0)
        int_move_toward(&D_L15_002221DC, 0x2BF20, 1);
    if (*(f32 *)(state + 0x260) > 0.0f) {
        PalObjectCallback cb = control_boss_shell_draw;
        callback_list_append_pal(&D_L15_00222518, cb, obj);
    }
    control_boss_update_parts(obj);
    control_boss_closeup_camera(obj);
}
