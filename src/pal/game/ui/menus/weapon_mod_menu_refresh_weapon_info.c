/* cflags: -O2 -G8 -Wa,-G0 -Wuninitialized */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

s32 libc_sprintf(void *, const char *, ...); /* extern */
s32 text_get(s32);                       /* extern */
s32 weapon_menu_slot_get_weapon(s32);                       /* extern */
void gui_element_set_fill_fraction_pal(s32, s32, s32, f32, f32);  /* extern */
s32 weapon_get_display_name(s32, s32, s32, s32, s32);   /* extern */
u32 ui_palette_get_color(s32, s32);                  /* extern */
s32 ui_id_offset_pal(void *, s32);               /* extern */
s32 gui_element_set_text(u32, const char *);                  /* extern */
s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);   /* extern */
s32 gui_context_current_pal(void *);                    /* extern */
void *local_hero_get_pal(s32);                     /* extern */
s16 weapon_get_level_pal(s32, s32);                  /* extern */
s32 weapon_get_ammo_pal(s32, s32);                  /* extern */
s16 weapon_get_max_ammo_pal(s32, s32);                  /* extern */
f32 weapon_get_level_progress(s32, s32);                  /* extern */
s32 weapon_get_display_damage_owned(void *, s32);               /* extern */
void *weapon_def_get_pal(s32, s32);                /* extern */
extern char weapon_mod_menu_ammo_format[];
extern char weapon_mod_number_format[];
extern s32 D_00221980;
extern s32 D_00221988;
extern u8 weapon_mod_menus[];

/* Updates the selected record text and its associated interface controls. */
void weapon_mod_menu_refresh_weapon_info(void *arg0) {
    const char *format;
    s32 temp_16;
    s32 temp_16_2;
    s32 temp_16_3;
    s32 temp_16_4;
    s32 temp_16_5;
    s32 temp_16_6;
    s32 temp_17;
    s32 temp_17_2;
    s32 temp_17_3;
    s32 temp_20;
    s32 temp_2;
    u8 *temp_21;
    void *temp_2_2;

    temp_2 = gui_context_current_pal(arg0);
    temp_21 = (temp_2 * 0x74) + weapon_mod_menus;
    temp_20 = weapon_menu_slot_get_weapon(M2C_FIELD(temp_21, s32 *, 0xC));
    temp_2_2 = local_hero_get_pal(temp_2);
    format = weapon_mod_menu_ammo_format;
    temp_17 = weapon_get_ammo_pal(M2C_FIELD(temp_2_2, s32 *, 0x26E4), temp_20);
    libc_sprintf((void *)((unsigned char *)(temp_21) + (28)), format, temp_17,
                  weapon_get_max_ammo_pal(M2C_FIELD(temp_2_2, s32 *, 0x26E4), temp_20));
    libc_sprintf((void *)((unsigned char *)(temp_21) + (52)), weapon_mod_number_format,
                  weapon_get_level_pal(M2C_FIELD(temp_2_2, s32 *, 0x26E4), temp_20) + 1);
    if (temp_20 == 8) {
        temp_16 = ui_id_offset_pal(&D_00221980, 72);
        gui_element_set_text((u32)temp_16, (const char *)text_get(13490));
        libc_sprintf((void *)((unsigned char *)(temp_21) + (44)), weapon_mod_number_format,
                      weapon_get_display_damage_owned((void *)M2C_FIELD(temp_2_2, s32 *, 0x26E4), 8));
    } else {
        temp_16_2 = ui_id_offset_pal(&D_00221980, 72);
        gui_element_set_text((u32)temp_16_2, (const char *)text_get(9119));
        libc_sprintf((void *)((unsigned char *)(temp_21) + (44)), weapon_mod_number_format,
                      weapon_get_display_damage_owned((void *)M2C_FIELD(temp_2_2, s32 *, 0x26E4), temp_20));
    }
    temp_16_3 = ui_id_offset_pal(&D_00221980, 63);
    gui_element_set_text((u32)temp_16_3, (const char *)weapon_get_display_name(temp_2, temp_20, 1, 1, 1));
    temp_16_4 = ui_id_offset_pal(&D_00221988, 83);
    gui_element_set_text((u32)temp_16_4, (const char *)text_get(M2C_FIELD(weapon_def_get_pal(temp_20, 0), s16 *, 0xA)));
    temp_17_2 = ui_palette_get_color(1, 2);
    temp_16_5 = ui_palette_get_color(1, 0);
    gui_element_set_corner_colors(ui_id_offset_pal(&D_00221980, 69), temp_17_2, temp_16_5, temp_17_2, temp_16_5);
    temp_17_3 = ui_id_offset_pal(&D_00221980, 67);
    temp_16_6 = ui_id_offset_pal(&D_00221980, 69);
    gui_element_set_fill_fraction_pal(temp_17_3, temp_16_6, 0,
                  weapon_get_level_progress(M2C_FIELD(temp_2_2, s32 *, 0x26E4), temp_20), 0.00400000019f);
    M2C_FIELD(temp_21, s32 *, 8) = (s32)(M2C_FIELD(temp_21, s32 *, 8) & ~2);
}
