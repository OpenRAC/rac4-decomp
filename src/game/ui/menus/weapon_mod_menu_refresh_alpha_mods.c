#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 weapon_menu_slot_get_weapon(s32 i);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern u32 alpha_mod_spare_count(void *p, s32 idx);
extern int alpha_mod_total_count(char *a, int b);
extern s32 alpha_mod_allows_weapon(s32 item, s32 mode);
extern s8 weapon_mod_number_format[];
extern s8 weapon_mod_menu_count_overflow_text[];
extern s32 weapon_mod_menu_alpha_widgets[];
extern s32 weapon_mod_menu_alpha_count_widgets[];
extern s32 D_221888;
extern u8 weapon_mod_menus_short[];

/* Colours the eight slot rows by availability and prints each slot's count. */
void weapon_mod_menu_refresh_alpha_mods(void) {
    s32 idx = gui_context_current();
    u8 *p = weapon_mod_menus_short + idx * 0x74;
    u8 *q = local_hero_get(idx);
    s32 item = weapon_menu_slot_get_weapon(*(s32 *)(p + 0xC));
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 n = alpha_mod_total_count(*(char **)(q + 0x26E4), i + 1);
        s32 cnt = alpha_mod_spare_count(*(void **)(q + 0x26E4), i + 1);

        if (n > 0) {
            if (alpha_mod_allows_weapon(item, i + 1) != 0) {
                if (*(s32 *)p == 2 && *(s32 *)(p + 0x18) == i) {
                    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_widgets[i * 2]), 0x80D0D0D0);
                    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_count_widgets[i]), 0x80D0D0D0);
                } else {
                    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_widgets[i * 2]), 0x80808080);
                    gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_count_widgets[i]), 0x80808080);
                }
            } else {
                gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_widgets[i * 2]), 0x80404040);
                gui_element_set_color(ui_id_offset(&D_221888, weapon_mod_menu_alpha_count_widgets[i]), 0x80404040);
            }
            if (cnt >= 100) {
                libc_sprintf((s8 *)(p + 0x38 + i * 4), weapon_mod_menu_count_overflow_text);
            } else {
                libc_sprintf((s8 *)(p + 0x38 + i * 4), weapon_mod_number_format, cnt);
            }
        }
    }
    *(s32 *)(p + 8) &= ~0x20;
}
