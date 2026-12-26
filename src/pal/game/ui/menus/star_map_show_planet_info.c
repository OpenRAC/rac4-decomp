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

typedef struct ChallengeSet {
    u8 pad0[0x8];
    s32 name_text;
    s32 extra_text;
    u8 pad10[0x10];
    s32 bolt_cost;
    s32 requirement_kind;
    s32 requirement_count;
    s32 x2C;
} ChallengeSet;

typedef struct PlayerProgress {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x26];
    s16 x36;
} PlayerProgress;

typedef struct RewardDisplay {
    s32 kind;
    s32 level;
    s32 image;
    u32 color;
    u8 pad10[0x4];
    s32 name_text;
    u8 pad18[0x8];
} RewardDisplay;

extern Page star_map_menus[];
extern s32 star_map_page;
extern PlayerProgress player_progress;
s32 challenge_menu_level = 1;
extern char D_0030B118[];
extern char D_0030B130[];
extern char star_map_planet_bolts_text[];
extern char star_map_planet_fee_text[];
extern char star_map_planet_first_multiplier_text[];
extern char star_map_planet_second_multiplier_text[];
extern char star_map_planet_challenge_count_text[];
extern char star_map_planet_optional_count_text[];
extern char star_map_multiplier_format[];
extern char star_map_count_format[];
char star_map_completed_count_text[8] = "";
char star_map_total_count_text[8] = "";
extern u8 planet_image_asset_table[];
extern s32 gui_context_current_pal(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_element_set_color(s32, u32);
extern void text_format_signed_number(char *, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_004C2118(s32);
extern void mission_rewards_copy(RewardDisplay *);
extern s32 level_get_challenge_set(s32);
extern ChallengeSet *challenge_set_get(s32);
extern s32 skill_point_count(s32);
extern s32 level_count_optional_challenges(s32);
extern s32 level_count_completed_optional_challenges(s32);
extern void asset_cache_release_handle(s32);
extern s32 asset_cache_request_pal(void *, s32);
extern s32 gui_image_set_source_pal(s32, s32);

static inline s32 slotCount(s32 kind)
{
    return (kind != 15 && kind != 35) ? 15 : 0;
}

// Fills an info panel for entry item (sibling of `destination_info_panel_update`): when item->x0
// is set, two formatted numbers and up to two coloured counts; otherwise a
// name, a slot count and an optional extra line. Then two images, and
// `level_get_challenge_set`(item->id) is stored in `challenge_menu_level`.
void star_map_show_planet_info(StarMapEntry *item)
{
    s32 player = gui_context_current_pal();
    Page *menu = &star_map_menus[player];
    ChallengeSet *level_info = challenge_set_get(level_get_challenge_set(item->id));
    PlayerProgress *totals;
    s32 cost;
    s32 total;
    s32 k;
    RewardDisplay c;
    RewardDisplay c2;

    if (item->locked) {
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x18), 1);
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x24), 0);
        totals = &player_progress;
        text_format_signed_number(D_0030B118, totals->xC, 0);
        text_format_signed_number(D_0030B130, level_info->bolt_cost, 0);
        libc_sprintf(star_map_planet_bolts_text, text_get(0x2EF6), D_0030B118);
        libc_sprintf(star_map_planet_fee_text, text_get(0x2EF6), D_0030B130);
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1D), star_map_planet_bolts_text);
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x21), star_map_planet_fee_text);
        cost = level_info->requirement_count;
        if (cost > 0) {
            k = func_004C2118(level_info->requirement_kind);
            libc_sprintf(star_map_planet_first_multiplier_text, star_map_multiplier_format, k);
            libc_sprintf(star_map_planet_second_multiplier_text, star_map_multiplier_format, cost);
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1F), star_map_planet_first_multiplier_text);
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x23), star_map_planet_second_multiplier_text);
            c.kind = 0;
            c.level = level_info->requirement_kind;
            mission_rewards_copy(&c);
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x1E), c.image);
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x22), c.image);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x1E), c.color);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x22), c.color);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1E), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1F), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x22), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x23), 1);
        } else if (level_info->x2C) {
            c.kind = 5;
            c2.kind = 5;
            c.level = level_info->x2C;
            c2.level = totals->x36;
            mission_rewards_copy(&c);
            mission_rewards_copy(&c2);
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x23), text_get(c.name_text));
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x1F), text_get(c2.name_text));
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x22), c.image);
            gui_element_set_image_index(ui_id_offset_pal(&star_map_page, 0x1E), c2.image);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x22), c.color);
            gui_element_set_color(ui_id_offset_pal(&star_map_page, 0x1E), c2.color);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x22), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1E), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x23), 1);
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x1F), 1);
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
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x25), text_get(level_info->name_text));
        libc_sprintf(star_map_planet_challenge_count_text, text_get(0x2EEA), skill_point_count(item->id), slotCount(item->id));
        gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x27), star_map_planet_challenge_count_text);
        gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x27), 1);
        if (item->has_extra_line) {
            gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x28), text_get(0x2EF8));
            gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x28), 1);
            total = level_count_optional_challenges(item->id);
            if (total > 0) {
                k = level_count_completed_optional_challenges(item->id);
                libc_sprintf(star_map_completed_count_text, star_map_count_format, k);
                libc_sprintf(star_map_total_count_text, star_map_count_format, total);
                libc_sprintf(star_map_planet_optional_count_text, text_get(0x2EF7), star_map_completed_count_text, star_map_total_count_text);
                gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x26), star_map_planet_optional_count_text);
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
    if (menu->image) {
        asset_cache_release_handle(menu->image);
    }
    menu->image = asset_cache_request_pal(planet_image_asset_table + (item->id - 1) % 20 * 8, -1);
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 9), menu->image);
    if (menu->frame) {
        asset_cache_release_handle(menu->frame);
    }
    menu->frame = asset_cache_request_pal(planet_image_asset_table + 0x2A8 + (item->id - 1) % 20 * 8, -1);
    gui_image_set_source_pal(ui_id_offset_pal(&star_map_page, 0xB), menu->frame);
    gui_element_set_text(ui_id_offset_pal(&star_map_page, 0x13), text_get(level_info->extra_text));
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xD), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xE), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0xF), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x16), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x15), 0);
    gui_element_set_visible(ui_id_offset_pal(&star_map_page, 0x14), 0);
    challenge_menu_level = level_get_challenge_set(item->id);
}
