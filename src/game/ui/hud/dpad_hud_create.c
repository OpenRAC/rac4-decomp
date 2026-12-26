#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct { s32 a; s32 b; s32 id; } Slot;
extern Slot dpad_hud_slot_elements[];
extern s32 dpad_hud_widgets;
extern u8 dpad_hud_states[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 dpad_hud_update_mask;
s32 D_0021F728[2] = { 13, 12 };
extern u8 ui_player_get_weapon_override(s32 arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void dpad_hud_build_ui(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern void *weapon_def_get(s32 arg0, s32 arg1);
extern s32 weapon_is_owned(s32, s32);

/* Creates the current player's d-pad panel and resets its fade. In multiplayer it also shows the
   icons of the weapons in the D_0021F728 list that the player owns. */
void dpad_hud_create(void)
{
    s32 player = gui_context_current();
    f32 *state = (f32 *)(dpad_hud_states + player * 0x64);
    u8 *hero;
    s32 i;
    f32 visibility;

    dpad_hud_build_ui();
    state[23] = 2.0f;
    state[24] = 1.0f;
    *(s32 *)state = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        visibility = (u8)(ui_player_get_weapon_override(player) ^ 1);
    } else {
        visibility = 1.0f;
    }
    state[2] = visibility;
    dpad_hud_update_mask = 0x1F;
    if (is_online_game != 0)
        return;
    if (D_0021EDD8 != 1)
        return;
    hero = local_hero_get(gui_context_current());
    for (i = 0; i < 4; i++) {
        if (weapon_is_owned(*(s32 *)(hero + 0x26E4), D_0021F728[i])) {
            s32 id = ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id);
            gui_element_set_image_index(id, *(u16 *)((u8 *)weapon_def_get(D_0021F728[i], 0) + 0x36));
            gui_element_set_visible(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), 1);
        } else {
            gui_element_set_visible(ui_id_offset(&dpad_hud_widgets, dpad_hud_slot_elements[i].id), 0);
        }
    }
}
