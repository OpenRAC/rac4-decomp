#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x68];
    f32 f68;
    u8 pad6C[0xB8 - 0x6C];
} QuickSelectState;

extern s32 is_online_game;
extern u32 D_0021EDD8;
extern s32 quick_select_widgets;
extern u8 quick_select[];
extern s32 gui_context_current(void);
extern s32 quick_select_get_highlighted_weapon(void);
extern s32 ui_id_offset(s32 *, s32);
extern s32 weapon_get_display_name(s32, s32, s64, s32, s32);
extern s32 ui_player_get_layout_forward(s32);
extern void gui_element_set_visible(s32, s32);
extern void gui_element_set_text(s32, s32);

static inline s32 func_004A8CB8_low(void) {
    return D_0021EDD8 < 2;
}

/* Updates the quick select weapon name for the highlighted entry, hiding it when nothing is
   highlighted. */
void quick_select_name_update(void) {
    s32 player = gui_context_current();
    s32 weapon = quick_select_get_highlighted_weapon();

    if (weapon) {
        s32 c;
        s64 flag;
        gui_element_set_visible(ui_id_offset(&quick_select_widgets, 0x2F), 1);
        c = ui_id_offset(&quick_select_widgets, 0x2F);
        flag = 0;
        if (is_online_game == 0) {
            flag = func_004A8CB8_low();
        }
        gui_element_set_text(c, weapon_get_display_name(player, weapon, flag, 0, 1));
        if (ui_player_get_layout_forward(player) == 4) {
            ((QuickSelectState *)(player * 0xB8 + (s32)quick_select))->f68 = 5.0f;
        }
    } else {
        gui_element_set_visible(ui_id_offset(&quick_select_widgets, 0x2F), 0);
    }
}
