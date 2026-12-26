#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 a, b, flags, selection;
    char pad10[0xC];
    char text1[0x10];
    char text2[0x8];
    char text3[0x40];
} Entry;
typedef struct {
    char pad[0xA];
    s16 label;
} Info2;
extern Entry weapon_mod_menus[];
extern char weapon_mod_menu_ammo_format[];
extern char weapon_mod_number_format[];
extern s32 D_00221880;
extern s32 D_00221888;
extern s32 libc_sprintf(char *, char *, ...);
extern s32 text_get(s32);
extern s32 weapon_menu_slot_get_weapon(s32);
extern void gui_element_set_fill_fraction(s32, s32, s32, f32, f32);
extern s32 weapon_get_display_name(s32, s32, s32, s32, s32);
extern s32 ui_palette_get_color(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s16 weapon_get_level(s32, s32);
extern s32 weapon_get_ammo(s32, s32);
extern s16 weapon_get_max_ammo(s32, s32);
extern f32 weapon_get_level_progress(s32, s32);
extern s32 weapon_get_display_damage_owned(s32, s32);
extern Info2 *weapon_def_get(s32, s32);

/* Rewrites the text panel and progress bar for the selected weapon and clears flag bit 1. Weapon
   id 8 gets a different label and value. */
void weapon_mod_menu_refresh_weapon_info(void)
{
    s32 context = gui_context_current();
    Entry *menu = weapon_mod_menus + context;
    s32 weapon = weapon_menu_slot_get_weapon(menu->selection);
    s32 hero = (s32)local_hero_get(context);
    s32 a, b;

    libc_sprintf(menu->text1, weapon_mod_menu_ammo_format, weapon_get_ammo(*(s32 *)(hero + 0x26E4), weapon), weapon_get_max_ammo(*(s32 *)(hero + 0x26E4), weapon));
    libc_sprintf(menu->text3, weapon_mod_number_format, weapon_get_level(*(s32 *)(hero + 0x26E4), weapon) + 1);
    if (weapon == 8) {
        s32 h = ui_id_offset(&D_00221880, 0x48);
        gui_element_set_text(h, text_get(0x34B2));
        libc_sprintf(menu->text2, weapon_mod_number_format, weapon_get_display_damage_owned(*(s32 *)(hero + 0x26E4), 8));
    } else {
        s32 h = ui_id_offset(&D_00221880, 0x48);
        gui_element_set_text(h, text_get(0x239F));
        libc_sprintf(menu->text2, weapon_mod_number_format, weapon_get_display_damage_owned(*(s32 *)(hero + 0x26E4), weapon));
    }
    gui_element_set_text(ui_id_offset(&D_00221880, 0x3F), weapon_get_display_name(context, weapon, 1, 1, 1));
    gui_element_set_text(ui_id_offset(&D_00221888, 0x53), text_get(weapon_def_get(weapon, 0)->label));
    a = ui_palette_get_color(1, 2);
    b = ui_palette_get_color(1, 0);
    gui_element_set_corner_colors(ui_id_offset(&D_00221880, 0x45), a, b, a, b);
    a = ui_id_offset(&D_00221880, 0x43);
    b = ui_id_offset(&D_00221880, 0x45);
    gui_element_set_fill_fraction(a, b, 0, weapon_get_level_progress(*(s32 *)(hero + 0x26E4), weapon), 0.004f);
    menu->flags &= ~2;
}
