#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct StarMapEntry {
    u8 locked;
    u8 has_extra_line;
    u8 pad2[0x2];
    s32 id;
} StarMapEntry;

typedef struct Page {
    u8 pad0[0x14];
    s32 image;
    s32 frame;
    u8 pad1C[0x23C];
} Page;

typedef struct Level {
    u8 pad0[0x8];
    s32 name;
} Level;

typedef struct RewardDisplay {
    s32 kind;
    s32 level;
    s32 image;
    u32 color;
    u8 pad10[0x10];
} RewardDisplay;

extern Page star_map_menus[];
extern s32 star_map_page;
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 player_dread_points[];
s32 challenge_menu_level = 1;
extern char destination_info_bolts_number_text[];
extern char destination_info_entry_fee_number_text[];
extern char destination_info_bolts_text[];
extern char destination_info_entry_fee_text[];
extern char destination_info_first_multiplier_text[];
extern char destination_info_second_multiplier_text[];
extern char destination_info_challenge_count_text[];
extern char destination_info_completion_text[];
extern char star_map_multiplier_format[];
extern char star_map_count_format[];
char destination_info_completed_count_text[8] = "";
char destination_info_total_count_text[8] = "";
extern u8 planet_image_asset_table[];
extern u8 destination_cup_image_assets[];
extern u8 destination_info_frame_image_asset[];
extern s32 gui_context_current_pal(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void text_format_signed_number(char *, s32, s32);
extern s32 cup_get_entry_fee(s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void cup_get_unlock_requirement(s32, s32 *, s32 *);
extern s32 func_004C2118(s32);
extern void mission_rewards_copy(RewardDisplay *);
extern s32 level_get_challenge_set(s32);
extern Level *challenge_set_get(s32);
extern s32 skill_point_count(s32);
extern s32 challenge_set_size(s32);
extern s32 challenge_set_count_completed(s32);
extern void asset_cache_release_handle(s32);
extern s32 cup_get_image_index(s32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);
extern s32 cup_get_description_text(s32);

static inline s32 slotCount(s32 kind)
{
    return (kind != 15 && kind != 35) ? 15 : 0;
}

/* Fills the information panel for entry `entry`, probably a travel destination. A locked entry (x0
   set) shows two formatted amounts and an optional pair of requirement counts; otherwise it
   shows a level name, counters and an optional done-out-of-needed line. It also loads the
   panel's two images. */
void destination_info_panel_update(StarMapEntry *entry)
{
    s32 context = gui_context_current_pal();
    Page *page = &star_map_menus[context];
    s32 kind = 1;
    RewardDisplay c;
    s32 a;
    s32 b;
    s32 n;
    s32 m;
    Level *level;

    if (is_online_game == 0 && D_0021EE58 == 1) {
        kind = 21;
    }
    if (entry->locked) {
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x18), 1);
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x24), 0);
        text_format_signed_number(destination_info_bolts_number_text, player_dread_points[0], 0);
        text_format_signed_number(destination_info_entry_fee_number_text, cup_get_entry_fee(entry->id), 0);
        libc_sprintf(destination_info_bolts_text, text_get(0x2EF6), destination_info_bolts_number_text);
        libc_sprintf(destination_info_entry_fee_text, text_get(0x2EF6), destination_info_entry_fee_number_text);
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1D), destination_info_bolts_text);
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x21), destination_info_entry_fee_text);
        a = 0;
        b = 0;
        cup_get_unlock_requirement(entry->id, &a, &b);
        if (a > 0) {
            n = func_004C2118(b);
            libc_sprintf(destination_info_first_multiplier_text, star_map_multiplier_format, n);
            libc_sprintf(destination_info_second_multiplier_text, star_map_multiplier_format, a);
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1F), destination_info_first_multiplier_text);
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x23), destination_info_second_multiplier_text);
            c.kind = 0;
            c.level = b;
            mission_rewards_copy(&c);
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x1E), c.image);
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x22), c.image);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x1E), c.color);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x22), c.color);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1E), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1F), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x22), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x23), 1);
        } else {
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1E), 0);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1F), 0);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x22), 0);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x23), 0);
        }
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x13), 0);
    } else {
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x18), 0);
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x24), 1);
        level = challenge_set_get(level_get_challenge_set(kind));
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x25), text_get(level->name));
        if (entry->id == 0) {
            libc_sprintf(destination_info_challenge_count_text, text_get(0x2EEA), skill_point_count(kind), slotCount(kind));
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x27), destination_info_challenge_count_text);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x27), 1);
        } else {
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x27), 0);
        }
        if (entry->has_extra_line) {
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x28), text_get(0x3480));
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x28), 1);
            n = challenge_set_size(entry->id);
            if (n > 0) {
                m = challenge_set_count_completed(entry->id);
                libc_sprintf(destination_info_completed_count_text, star_map_count_format, m);
                libc_sprintf(destination_info_total_count_text, star_map_count_format, n);
                libc_sprintf(destination_info_completion_text, text_get(0x2EF7), destination_info_completed_count_text, destination_info_total_count_text);
                gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x26), destination_info_completion_text);
                gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x26), 1);
            } else {
                gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x26), 0);
            }
        } else {
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x28), 0);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x26), 0);
        }
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x13), 1);
    }
    if (page->image) {
        asset_cache_release_handle(page->image);
    }
    if (entry->id == 0) {
        page->image = asset_cache_request_pal(planet_image_asset_table + entry->id % 20 * 8, -1);
    } else {
        page->image = asset_cache_request_pal(destination_cup_image_assets + cup_get_image_index(entry->id) * 8, -1);
    }
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 9), page->image);
    if (page->frame) {
        asset_cache_release_handle(page->frame);
    }
    page->frame = asset_cache_request_pal(destination_info_frame_image_asset, -1);
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 0xB), page->frame);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x13), text_get(cup_get_description_text(entry->id)));
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xD), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xE), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xF), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x16), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x15), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x14), 0);
    challenge_menu_level = level_get_challenge_set(1);
}
