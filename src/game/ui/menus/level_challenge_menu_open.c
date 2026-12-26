#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* The list fields (+0x2C, +0x50) read through a local s32 *list = screen->fF90 in their own blocks. Also covers frontbin pair func_FB_004CD350. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 level_image;
    s32 f14;
    u8 row_storage[0xF78];
    s32 list[0x1B];
    char count_text[0x40];
} LevelChallengeMenu;

typedef struct {
    s32 f0;
    s32 name_text;
    s32 f8;
    u8 completed;
    char fD[0x43];
} LevelChallengeRow;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
} ChallengeInfo;

extern s32 gui_context_current(void);
extern void level_challenge_menu_init_widgets(void);
extern s32 level_get_challenge_set(s32);
extern s32 challenge_set_level_get(s32);
extern s32 *challenge_set_get(s32);
extern s32 level_challenge_count(s32);
extern void level_challenge_get_info(s32, s32, ChallengeInfo *);
extern void ui_list_init_with_callback(s32 *, void *, s32, void *, s32, s32);
extern void ui_list_set_selected(s32 *, s32);
extern void ui_list_insert_row(s32 *, LevelChallengeRow *, s32);
extern void ui_anim_set_rect_from_element(s32 *, void *, s32);
extern void ui_anim_set_visible(s32 *, s32);
extern void *ui_id_offset(s32 *, s32);
extern void gui_group_append_element(s32, s32);
extern s32 gui_element_set_text(void *, char *);
extern void gui_element_set_image_index(void *, s32);
extern void gui_image_set_source(void *, s32);
extern s32 asset_cache_request(void *, s32);
extern void ui_window_set_rect_from_element(s32, s32, void *);
extern void ui_windows_set_count(s32, s32);
extern void ui_box_attach_before(s32, s32, s32, void *, s32);
extern void ui_boxes_set_count(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void level_challenge_menu_draw_row(void);
extern u8 D_0021F93B;
extern u8 D_0021F8E8;
extern s32 challenge_menu_level;
extern s32 current_level;
extern s32 challenge_menu_gui;
extern LevelChallengeMenu challenge_menu_screens[];
extern LevelChallengeRow level_challenge_menu_rows[];
extern u8 level_challenge_menu_level_image_assets[][8];
extern u8 level_challenge_menu_image_asset[];
extern char level_challenge_amount_format[];
extern char level_challenge_progress_format[];

/* Entries shown for the current level: none for levels 0xF and 0x23, else 15. */
static inline s32 entry_count(void)
{
    s32 level = challenge_set_level_get(challenge_menu_level);

    return (level != 0xF && level != 0x23) ? 0xF : 0;
}

/* Sets up the per-player list screen: title widgets, one row per entry, icons and the level name. */
void level_challenge_menu_open(void)
{
    s32 player;
    LevelChallengeMenu *screen;
    s32 i;
    s32 v;
    s32 n;
    s32 *p;
    LevelChallengeRow *s;
    ChallengeInfo info;

    player = gui_context_current();
    screen = &challenge_menu_screens[player];
    level_challenge_menu_init_widgets();
    if (D_0021F93B == 0 && D_0021F8E8 == 0) {
        challenge_menu_level = level_get_challenge_set(current_level);
    }
    screen->f0 = 1;
    screen->f4 = 0;
    ui_list_init_with_callback(screen->list, screen->row_storage, entry_count(), level_challenge_menu_draw_row, 0x27, 1);
    { s32 *list = screen->list; gui_group_append_element(challenge_menu_gui, list[0x2C / 4]); }
    ui_anim_set_rect_from_element(screen->list, ui_id_offset(&challenge_menu_gui, 0xB), 1);
    ui_anim_set_visible(screen->list, 1);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&challenge_menu_gui, 0xC));
    ui_windows_set_count(player, 1);
    v = challenge_menu_gui;
    ui_box_attach_before(player, 0, v, ui_id_offset(&challenge_menu_gui, 0xC), 0);
    ui_boxes_set_count(player, 1);
    screen->level_image = asset_cache_request(level_challenge_menu_level_image_assets[challenge_set_level_get(challenge_menu_level)], -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 0xD), 1);
    gui_image_set_source(ui_id_offset(&challenge_menu_gui, 0xD), screen->level_image);
    for (i = 0; i < entry_count(); i++) {
        level_challenge_get_info(challenge_set_level_get(challenge_menu_level), i, &info);
        s = &level_challenge_menu_rows[i];
        ui_list_insert_row(screen->list, s, -1);
        level_challenge_get_info(challenge_set_level_get(challenge_menu_level), i, &info);
        s->name_text = info.f0;
        s->f8 = info.f4;
        s->completed = info.f14;
        libc_sprintf(s->fD, level_challenge_amount_format, info.fC, text_get(0x282));
    }
    {
        s32 *list = screen->list;
        if (list[0x50 / 4] > 0) {
            ui_list_set_selected(screen->list, 0);
        }
    }
    screen->fC = asset_cache_request(level_challenge_menu_image_asset, -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 4), 1);
    gui_image_set_source(ui_id_offset(&challenge_menu_gui, 4), screen->fC);
    screen->f14 = asset_cache_request(level_challenge_menu_image_asset - 0x70, -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&challenge_menu_gui, 1), screen->f14);
    n = level_challenge_count(challenge_set_level_get(challenge_menu_level));
    libc_sprintf(screen->count_text, level_challenge_progress_format, n, entry_count());
    gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x11), screen->count_text);
    p = challenge_set_get(challenge_menu_level);
    gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x12), 0);
    if (p != 0) {
        gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x12), text_get(p[2]));
    }
    screen->f8 = 7;
}
