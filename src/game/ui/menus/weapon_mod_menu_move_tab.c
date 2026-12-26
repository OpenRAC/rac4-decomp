#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 f0, f4, flags, fC, tab;
    char tail[0x60];
} WeaponModMenu;
extern WeaponModMenu weapon_mod_menus[];
extern s32 D_00221888;
extern s32 gui_context_current(void), ui_id_offset(s32 *, s32), gui_text_box_reset_scroll(u32);
extern void weapon_mod_menu_unhighlight_tab(void), weapon_mod_menu_highlight_tab(void), ui_play_sound(s32);
extern s32 index_step_apply(s32 *, s32, s32, void (*)(void), void (*)(void), s32 (*)(s32));
/* Moves among the three tabs; on a move it plays sound 0, restarts three widgets and sets flag
   bit 3 to scroll to the new tab. */
void weapon_mod_menu_move_tab(s32 reverse)
{
    WeaponModMenu *menu = weapon_mod_menus + gui_context_current();
    if (index_step_apply(&menu->tab, 3, reverse, weapon_mod_menu_unhighlight_tab, weapon_mod_menu_highlight_tab, 0)) {
        ui_play_sound(0);
        gui_text_box_reset_scroll(ui_id_offset(&D_00221888, 83));
        gui_text_box_reset_scroll(ui_id_offset(&D_00221888, 80));
        gui_text_box_reset_scroll(ui_id_offset(&D_00221888, 81));
        menu->flags |= 8;
    }
}
