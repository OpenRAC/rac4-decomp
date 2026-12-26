#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 phase;
    u8 pad[0x70];
} WeaponModMenu;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);

extern s8 weapon_mod_menu_three_prompt_format[];
extern s8 weapon_mod_menu_two_prompt_format[];
extern s32 D_00221880;
extern s8 weapon_mod_menu_prompt_text[];
extern WeaponModMenu weapon_mod_menus[];

/* Rebuilds the button prompt string, with an extra entry in phase 2 (alpha mods), and shows it. */
void weapon_mod_menu_refresh_prompt(void) {
    WeaponModMenu *menu;

    menu = &weapon_mod_menus[gui_context_current()];
    gui_element_set_text(ui_id_offset(&D_00221880, 0x41), weapon_mod_menu_prompt_text);
    if (menu->phase == 2) {
        s8 *format = weapon_mod_menu_three_prompt_format;
        s32 a = text_get(0x30D1);
        s32 b = text_get(0x30D2);
        libc_sprintf(weapon_mod_menu_prompt_text, format, a, b, text_get(0x2350));
    } else {
        s8 *format = weapon_mod_menu_two_prompt_format;
        s32 a = text_get(0x234F);
        libc_sprintf(weapon_mod_menu_prompt_text, format, a, text_get(0x2350));
    }
}
