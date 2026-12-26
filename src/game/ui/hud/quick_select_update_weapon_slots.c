#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x8C];
    s32 f8C;
    u8 pad90[0x28];
} Type1;

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
} Type2;

extern s32 ui_palette_get_omega_mod_color(s32 kind);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void quick_select_set_weapon_icon(s32 slot, s32 kind);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_multiplayer_only(s32 arg0);
extern s32 weapon_is_owned(u8 *a0, s32 a1);
extern u8 weapon_get_omega_mod(s32 base, s32 i);

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s32 quick_select_slot_widget_order[];
extern s32 quick_select_page_items[];
extern s32 quick_select_widgets_short;
extern Type1 quick_select_short[];

/* Updates up to 8 UI weapon-slot widgets based on availability and mode flags. */
void quick_select_update_weapon_slots(void) {
    s32 index = gui_context_current();
    Type1 *p = &quick_select_short[index];
    Type2 *obj = (Type2 *)local_hero_get(index);
    s32 *row = &quick_select_page_items[p->f8C * 8];
    s32 *col = quick_select_slot_widget_order;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (row[i] != 0 && (u8)weapon_is_owned(obj->f26E4, row[i]) != 0 &&
            !(is_online_game == 0 && D_0021EDD8 == 0 && weapon_is_multiplayer_only(i) != 0)) {
            s32 val = weapon_get_omega_mod((s32)obj->f26E4, row[i]);
            s32 h;
            gui_element_set_visible(ui_id_offset(&quick_select_widgets_short, col[i] + 0x18), val > 0);
            h = ui_id_offset(&quick_select_widgets_short, col[i] + 0x18);
            gui_element_set_color(h, ui_palette_get_omega_mod_color(val));
            quick_select_set_weapon_icon(ui_id_offset(&quick_select_widgets_short, col[i] + 0xF), row[i]);
        } else {
            gui_element_set_visible(ui_id_offset(&quick_select_widgets_short, col[i] + 0x18), 0);
            quick_select_set_weapon_icon(ui_id_offset(&quick_select_widgets_short, col[i] + 0xF), 0);
        }
    }
}
