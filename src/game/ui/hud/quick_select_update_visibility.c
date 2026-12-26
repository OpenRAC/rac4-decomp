#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0x34];
    f32 f34;
    char p38[128];
} Type1;
extern Type1 quick_select[];
extern s32 gui_context_current(void);
extern s32 ui_player_get_weapon_override(s32);
extern s32 ui_player_get_equipped_weapon(s32);
extern s32 ui_value_approach_or_snap(f32 *, f32);
extern void quick_select_apply_fade(void);

/* Interpolates the active record's state and calls its change handler. */
void quick_select_update_visibility(void)
{
    s32 state = 0;
    s32 i = gui_context_current();
    Type1 *p = &quick_select[i];
    if (!ui_player_get_weapon_override(i) || ui_player_get_equipped_weapon(i) != 1)
        state = 1;
    if (ui_value_approach_or_snap(&p->f34, (f32)state))
        quick_select_apply_fade();
}
