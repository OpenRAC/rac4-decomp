#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 dirty_flags;
    s32 selected_weapon;
    s32 selected_tab;
    s32 f14;
    s32 f18;
    u8 pad1C[0x48];
    s32 f64;
    s32 f68;
    s32 f6C;
    u8 pad70[4];
} WeaponModMenu; /* 0x74 */

typedef struct {
    u8 pad0[0x26E4];
    void* f26E4;
} State004C1640;

typedef struct {
    u8 pad0[0x2318];
    s32 held_item;
    u8 pad231C[0xBE4];
    void** f2F00;
} Hero;

typedef struct {
    s32 icon_element;
    s32 f4;
    s32 omega_element;
} WeaponModWeaponWidgets; /* 0xC */

typedef struct {
    s32 f0;
    s32 f4;
} WeaponModWidgets;

extern WeaponModMenu weapon_mod_menus[];
extern void* D_00221880;
extern void* D_00221888;
extern u8 menu_image_assets[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern Hero* D_0021EDB8;
extern Hero* hero_list[10];
extern s32* hero_count_ptr;
extern WeaponModWeaponWidgets weapon_mod_menu_weapon_widgets[10];
extern WeaponModWidgets weapon_mod_menu_omega_widgets[10];
extern WeaponModWidgets weapon_mod_menu_alpha_widgets[8];
extern s32 weapon_mod_menu_alpha_count_widgets[8];

u8 weapon_mod_menu_sizes_pending = 1;
f32 weapon_mod_menu_alpha_icon_width = 0;
f32 weapon_mod_menu_alpha_icon_height = 0;
f32 weapon_mod_menu_alpha_icon_small_width = 0;
f32 weapon_mod_menu_alpha_icon_small_height = 0;
f32 weapon_mod_menu_alpha_count_width = 0;
f32 weapon_mod_menu_alpha_count_height = 0;

s32 gui_context_current(void);
State004C1640* local_hero_get(s32);
void weapon_mod_menu_create_widgets(void);
void* ui_id_offset(void*, s32);
void gui_element_set_image_index(void*, s32);
s32 asset_cache_request(void*, s32);
s32 gui_image_set_source(void*, s32);
void gui_element_set_visible(void*, s32);
s32 weapon_menu_slot_get_weapon(s32);
s32 weapon_is_owned(void*, s32);
s32 ui_player_get_equipped_weapon(s32);
void gui_element_get_rect(void*, f32*, f32*, s32*, s32*);
void gui_element_set_position(void*, f32, f32);
void* weapon_def_get(s32, s32);
s32 weapon_get_omega_mod(void*, s32);
s32 ui_palette_get_omega_mod_color(s32);
void gui_element_set_color(void*, s32);
void weapon_mod_menu_fill_mod_slots(void);
s32 omega_mod_is_owned(void*, s32);
void* omega_mod_def_get(s32);
void gui_element_get_size(void*, f32*, f32*);
s32 alpha_mod_total_count(void*, s32);
void* alpha_mod_def_get(s32);
void weapon_mod_menu_unhighlight_tab(void);
void ui_window_set_rect_from_element(s32, s32, void*);
void ui_windows_set_count(s32, s32);
void ui_box_attach_before();
void weapon_mod_menu_highlight_weapon(void);
void weapon_mod_menu_highlight_tab(void);
void ui_boxes_set_count(s32, s32);
void gui_element_set_size(void *, f32, f32);

/* Builds the weapon mod screen for the current context: loads its images, lays out the ten
   weapon slots and the two sets of eight mods, and preselects the weapon the hero holds. */
void weapon_mod_menu_init(void) {
    f32 x;
    f32 y;
    s32 sp8;
    s32 context;
    s32 held_weapon;
    WeaponModMenu* menu;
    State004C1640* hero;
    s32 i;
    s32 m;
    s32 a;
    s32 j;
    s32 k;
    void *w;
    s32 s3;
    s32 s4;
    s32 s1;

    context = gui_context_current();
    held_weapon = -1;
    menu = &weapon_mod_menus[context];
    hero = local_hero_get(context);

    menu->f0 = 0;
    menu->selected_tab = 0;
    menu->f14 = 0;
    menu->f18 = 0;
    menu->selected_weapon = 0;
    menu->f64 = 0;
    weapon_mod_menu_create_widgets();
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x1D), 1);

    menu->f68 = asset_cache_request(menu_image_assets + 8, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x22), 1);
    gui_image_set_source(ui_id_offset(&D_00221880, 0x22), menu->f68);

    menu->f6C = asset_cache_request(menu_image_assets, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221880, 0x21), 1);
    gui_image_set_source(ui_id_offset(&D_00221880, 0x21), menu->f6C);

    if (is_online_game == 0) {
        if (D_0021EDD8 == 0) {
            held_weapon = D_0021EDB8->held_item;
        } else if (D_0021EDD8 == 1) {
            {
                Hero** p = hero_list;
                Hero* obj = *p;
                for (j = 0; j < 10; j++) {
                    if (obj != NULL && ((s32)obj->f2F00[0x1A0 / 4] & 0x40)) {
                        held_weapon = obj->held_item;
                    }
                    obj = *++p;
                }
            }
        }
    }

    for (a = 0; a < *hero_count_ptr; a++) {
        gui_element_set_visible(ui_id_offset(&D_00221880, a + 0xDC), 0);
    }

    menu->selected_weapon = -1;
    for (s3 = 0; s3 < 10; s3++) {
        s4 = weapon_menu_slot_get_weapon(s3);
        gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].omega_element), 0);
        if (weapon_is_owned(hero->f26E4, s4) != 0) {
            if (menu->selected_weapon < 0) {
                menu->selected_weapon = s3;
            }
            if (s4 == held_weapon && s4 >= 0) {
                menu->selected_weapon = s3;
            }
            for (s1 = 0; s1 < *hero_count_ptr; s1++) {
                if (s4 == ui_player_get_equipped_weapon(s1)) {
                    gui_element_get_rect(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].icon_element), &x, &y, &sp8, &sp8);
                    gui_element_set_position(ui_id_offset(&D_00221880, s1 + 0xDC), x, y);
                    gui_element_set_visible(ui_id_offset(&D_00221880, s1 + 0xDC), 1);
                }
            }
            gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].icon_element), 1);
            gui_element_set_image_index(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].icon_element), *(u16*)((u8*)weapon_def_get(s4, 0) + 0x36));
            gui_element_set_image_index(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].omega_element), 0x7581);
            {
                s32 ret = weapon_get_omega_mod(hero->f26E4, s4);
                if (ret != 0) {
                    gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].omega_element), 1);
                    gui_element_set_color(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].omega_element), ui_palette_get_omega_mod_color(ret));
                }
            }
        } else {
            gui_element_set_visible(ui_id_offset(&D_00221880, weapon_mod_menu_weapon_widgets[s3].icon_element), 0);
        }
    }

    weapon_mod_menu_fill_mod_slots();
    for (i = 1; i < 9; i++) {
        if (omega_mod_is_owned(hero->f26E4, i) != 0) {
            gui_element_set_image_index(ui_id_offset(&D_00221888, weapon_mod_menu_omega_widgets[i].f0), *(u16*)((u8*)omega_mod_def_get(i) + 0x14));
        } else {
            gui_element_set_image_index(ui_id_offset(&D_00221888, weapon_mod_menu_omega_widgets[i].f0), 0x754B);
            gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_omega_widgets[i].f0), 0x80404040);
        }
    }

    if (weapon_mod_menu_sizes_pending != 0) {
        weapon_mod_menu_sizes_pending = 0;
        gui_element_get_size(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[0].f0), &weapon_mod_menu_alpha_icon_width, &weapon_mod_menu_alpha_icon_height);
        gui_element_get_size(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_count_widgets[0]), &weapon_mod_menu_alpha_count_width, &weapon_mod_menu_alpha_count_height);
        weapon_mod_menu_alpha_count_width *= 0.75f;
        weapon_mod_menu_alpha_count_height *= 0.75f;
        weapon_mod_menu_alpha_icon_small_width = weapon_mod_menu_alpha_icon_width * 0.75f;
        weapon_mod_menu_alpha_icon_small_height = weapon_mod_menu_alpha_icon_height * 0.75f;
    }

    for (m = 0; m < 8; m++) {
        gui_element_set_size(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_count_widgets[m]), weapon_mod_menu_alpha_count_width, weapon_mod_menu_alpha_count_height);
        if (alpha_mod_total_count(hero->f26E4, m + 1) != 0) {
            gui_element_set_size(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[m].f0), weapon_mod_menu_alpha_icon_small_width, weapon_mod_menu_alpha_icon_small_height);
            gui_element_set_visible(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_count_widgets[m]), 1);
            gui_element_set_image_index(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[m].f0), *(u16*)((u8*)alpha_mod_def_get(m + 1) + 0x1C));
        } else {
            gui_element_set_size(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[m].f0), weapon_mod_menu_alpha_icon_width, weapon_mod_menu_alpha_icon_height);
            gui_element_set_visible(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_count_widgets[m]), 0);
            gui_element_set_color(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[m].f0), 0x80404040);
            gui_element_set_image_index(ui_id_offset(&D_00221888, weapon_mod_menu_alpha_widgets[m].f0), 0x754B);
        }
    }

    for (a = 0; a < 3; a++) {
        menu->selected_tab = a;
        weapon_mod_menu_unhighlight_tab();
    }
    menu->selected_tab = 0;

    ui_window_set_rect_from_element(context, 0, ui_id_offset(&D_00221880, 0x23));
    ui_windows_set_count(context, 1);
    w = D_00221880;
    ui_box_attach_before(context, 0, w, ui_id_offset(&D_00221880, 0x23), 0);
    w = D_00221880;
    ui_box_attach_before(context, 1, w, ui_id_offset(&D_00221880, 0x23), 0);
    ui_box_attach_before(context, 2, ui_id_offset(&D_00221888, 0x29), ui_id_offset(&D_00221888, 0x2B), 0);
    ui_box_attach_before(context, 3, ui_id_offset(&D_00221888, 0x29), ui_id_offset(&D_00221888, 0x2B), 0);
    weapon_mod_menu_highlight_weapon();
    weapon_mod_menu_highlight_tab();
    ui_boxes_set_count(context, 2);
    menu->dirty_flags = 0xFF;
}
