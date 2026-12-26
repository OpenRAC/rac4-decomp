#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char pad[0x98];
    s32 flags;
    f32 override_blend;
    char tail[0x18];
} QuickSelectState;
extern QuickSelectState quick_select_pal[];
extern f32 math_approach_fraction_pal(f32 *value, f32 target, f32 fraction, f32 minimum);
extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 gui_context_current_pal(void);

/* Eases a quick select value toward the player's `ui_player_get_weapon_override` flag and marks the menu for
   redraw while it moves. */
void quick_select_update_override_blend(void)
{
    s32 player = gui_context_current_pal();
    QuickSelectState *menu = (QuickSelectState *)((u32)player * 0xB8 + (u32)quick_select_pal);
    if (math_approach_fraction_pal(&menu->override_blend, (f32)ui_player_get_weapon_override(player), 0.0f, 0.24000001f) != 0.0f) {
        quick_select_pal[player].flags |= 0x100;
    }
}
