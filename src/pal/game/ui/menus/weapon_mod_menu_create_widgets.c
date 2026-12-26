#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct WeaponModMenu {
    u8 pad0[0x1C];
    char x1C[0x10];
    char x2C[0x8];
    char x34[0x4];
    char alpha_count_texts[8][4];
    u8 pad58[0x1C];
} WeaponModMenu;

typedef struct GameSettings {
    u8 pad0[0xBD];
    u8 xBD;
} GameSettings;

typedef struct Item {
    s32 id;
    u8 pad4[0x8];
} Item;

typedef struct WeaponModWidgets {
    s32 id;
    s32 x4;
} WeaponModWidgets;

typedef struct Count {
    s32 n;
} Count;

extern WeaponModMenu weapon_mod_menus[];
extern s32 D_00221980;
extern s32 D_00221988;
extern GameSettings game_settings;
extern Count *hero_count_ptr;
extern Item weapon_mod_menu_weapon_widgets[];
extern WeaponModWidgets weapon_mod_menu_slot_elements[];
extern WeaponModWidgets weapon_mod_menu_weapon_mod_icons[];
extern s32 weapon_mod_menu_alpha_count_widgets[];
extern WeaponModWidgets weapon_mod_menu_alpha_widgets[];
extern WeaponModWidgets weapon_mod_menu_omega_widgets[];
extern s32 weapon_mod_menu_detail_shadow_elements[];
extern s32 gui_context_current_pal(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_set_page_root(s32, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void gui_group_create(s32);
extern s32 gui_group_append_element();
extern void gui_element_set_fill_fraction_pal(s32, s32, s32, f32, f32);
extern void gui_group_set_flag(s32, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_size(s32, f32, f32);
extern void gui_page_add_element(s32);
extern s32 ui_player_get_color_pal(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 gui_text_box_set_scroll_pal(s32, s32, s32, f32);
extern s32 gui_text_box_set_option_pal();
extern void gui_text_box_set_layout_pal(s32, s32, s32);
extern s32 weapon_mod_menu_weapon_slot_color(s32, s32);

/* Creates and arranges the weapon mod screen's widgets: scales chosen from byte 0xBD of
   `game_settings` (probably the language), labels, one colored marker per entry counted at `hero_count_ptr`
   and the weapon and mod widget tables. */
void weapon_mod_menu_create_widgets(void)
{
    s32 context = gui_context_current_pal();
    f32 one = 1.0f;
    WeaponModMenu *menu = &weapon_mod_menus[context];
    GameSettings *profile;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 h;
    s32 g;
    f32 scale;
    f32 rate;

    gui_layout_instantiate(&D_00221980, 0x1F, -1);
    gui_set_page_root(0xF, D_00221980);
    gui_group_create(ui_id_offset_pal(&D_00221980, -1));
    g = D_00221980;
    gui_group_append_element(g, ui_id_offset_pal(&D_00221980, -1));
    h = ui_id_offset_pal(&D_00221980, 0x4C);
    gui_element_set_fill_fraction_pal(h, ui_id_offset_pal(&D_00221980, -1), 0, one, 0.0f);
    gui_group_set_flag(ui_id_offset_pal(&D_00221980, -1), 1, 1);
    gui_layout_instantiate(&D_00221988, 0x20, -1);
    gui_group_append_element(ui_id_offset_pal(&D_00221980, -1), D_00221988);
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x3C), text_get(0x3050));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x3D), text_get(0x3051));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x3E), text_get(0x3052));
    profile = &game_settings;
    if (profile->xBD == 2) {
        scale = 0.87f;
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3C), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3D), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3E), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221988, 0x4F), 0.98f, 0.98f);
    }
    if (profile->xBD == 3) {
        scale = 0.95f;
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3C), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3D), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3E), one, one);
    }
    if (profile->xBD == 4) {
        scale = 0.95f;
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3C), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3D), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x3E), one, one);
        gui_element_set_size(ui_id_offset_pal(&D_00221988, 0x4F), 0.88f, 0.88f);
    }
    if (profile->xBD == 5) {
        scale = 0.9f;
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4A), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x48), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x47), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x42), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x4B), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x49), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221980, 0x46), scale, scale);
        gui_element_set_size(ui_id_offset_pal(&D_00221988, 0x4F), 0.85f, 0.85f);
    }
    for (i = 0; i < hero_count_ptr->n; i++) {
        gui_page_add_element(ui_id_offset_pal(&D_00221980, i + 0xDC));
        gui_element_set_size(ui_id_offset_pal(&D_00221980, i + 0xDC), 0.04f, 0.0533332f);
        gui_element_set_color(ui_id_offset_pal(&D_00221980, i + 0xDC), ui_player_get_color_pal(i, 0));
        gui_element_set_image_index(ui_id_offset_pal(&D_00221980, i + 0xDC), 0x7581);
        g = D_00221980;
        gui_group_append_element(g, ui_id_offset_pal(&D_00221980, i + 0xDC));
    }
    rate = 0.00031f;
    gui_element_set_text(ui_id_offset_pal(&D_00221988, 0x4F), text_get(0x3053));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x48), text_get(0x239F));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x4A), text_get(0x239E));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x47), text_get(0x3054));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x42), text_get(0x3055));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x40), text_get(0x239C));
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x4B), menu->x1C);
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x49), menu->x2C);
    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x46), menu->x34);
    gui_text_box_set_options(ui_id_offset_pal(&D_00221988, 0x53), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&D_00221988, 0x53), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&D_00221988, 0x53), 0xB4, 10, rate);
    gui_element_set_text(ui_id_offset_pal(&D_00221988, 0x51), text_get(0x304F));
    gui_text_box_set_options(ui_id_offset_pal(&D_00221988, 0x51), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset_pal(&D_00221988, 0x51), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&D_00221988, 0x51), 0xB4, 10, rate);
    gui_element_set_text(ui_id_offset_pal(&D_00221988, 0x50), text_get(0x304E));
    gui_text_box_set_options(ui_id_offset_pal(&D_00221988, 0x50), 1, 1, 1, 0, 0, 1, 0, 0);
    gui_text_box_set_option_pal(ui_id_offset_pal(&D_00221988, 0x50), 0x400, 1);
    gui_text_box_set_layout_pal(ui_id_offset_pal(&D_00221988, 0x50), 0, 1);
    gui_element_set_shadow(ui_id_offset_pal(&D_00221988, 0x50), 1);
    gui_text_box_set_scroll_pal(ui_id_offset_pal(&D_00221988, 0x50), 0xB4, 20, 0.001f);
    for (i = 0; i < 10; i++) {
        gui_element_set_shadow(ui_id_offset_pal(&D_00221980, weapon_mod_menu_weapon_widgets[i].id), 1);
        h = ui_id_offset_pal(&D_00221980, weapon_mod_menu_weapon_widgets[i].id);
        gui_element_set_color(h, weapon_mod_menu_weapon_slot_color(i, 0));
    }
    for (j = 9; j >= 0; j--) {
        gui_element_set_shadow(ui_id_offset_pal(&D_00221980, weapon_mod_menu_slot_elements[9 - j].id), 1);
        gui_element_set_shadow(ui_id_offset_pal(&D_00221988, weapon_mod_menu_weapon_mod_icons[9 - j].id), 1);
    }
    for (k = 0; k < 8; k++) {
        gui_element_set_text(ui_id_offset_pal(&D_00221988, weapon_mod_menu_alpha_count_widgets[k]), menu->alpha_count_texts[k]);
        gui_element_set_shadow(ui_id_offset_pal(&D_00221988, weapon_mod_menu_alpha_widgets[k].id), 1);
        gui_element_set_shadow(ui_id_offset_pal(&D_00221988, weapon_mod_menu_omega_widgets[k + 1].id), 1);
    }
    for (l = 5; l >= 0; l--) {
        gui_element_set_shadow(ui_id_offset_pal(&D_00221988, weapon_mod_menu_detail_shadow_elements[5 - l]), 1);
    }
}
