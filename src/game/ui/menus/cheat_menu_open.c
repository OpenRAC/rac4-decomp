#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[4];
    s32 group[5];
} Row;

typedef struct {
    s32 state;
    u8 locked;
    char pad5[7];
    s32 descId;
    s32 titleId;
    s32 requirement;
    s32 pad18;
    s32 textIds[0x15];
    Row *row;
    char name[4];
} Item;

typedef struct {
    char pad0[0x2C];
    s32 element;
} UiList;

typedef struct {
    char pad0[0x18];
    Row rows[12];
    UiList list;
    char pad168[0x3C];
} Screen;

extern s32 libc_sprintf(s8 *, s8 *, ...);
extern s32 text_get(s32);
extern s32 ui_player_get_anim_frame(s32);
extern u32 ui_palette_get_color(s32, s32);
extern void ui_anim_set_visible(void *, s32);
extern void ui_anim_set_rect_from_element(void *, s32, s32);
extern void ui_list_init_with_callback(void *, void *, s32, void *, s32, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 skill_point_completed_count(void);
extern s32 bonus_goal_count_earned(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern void gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 gui_element_set_visible(s32, s64);
extern s32 gui_element_set_text(s32, u32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_context_current(void);
extern s32 gui_set_page_root(s32, s32);
extern s32 gui_group_append_element(s32, s32);
extern void cheat_menu_draw_row(void);
extern s32 cheat_menu_widgets;
extern u8 cheat_values[2];
extern u8 first_player_color_cheat;
extern u8 second_player_color_cheat;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s8 cheat_menu_row_format[];
extern s8 cheat_menu_requirement_format[];
extern s8 cheat_menu_prompt_text[];
extern Screen cheat_menu_screens[];
extern Item cheat_menu_entries[];

/* Builds the twelve-row cheat menu: headings, then per option its name and value, or a locked
   placeholder and the requirement, plus the two color swatches of option 2. */
void cheat_menu_open(void) {
    s32 player = gui_context_current();
    Screen *screen = &cheat_menu_screens[player];
    s32 first_text;
    s32 b;
    s32 widget;
    s32 i;
    s32 same;
    s64 flag;
    s32 cell;
    UiList *list;
    Row *row;
    s32 *group;
    s8 *title;
    s8 *fmt;
    s32 locked;
    s32 none = -1;

    gui_layout_instantiate(&cheat_menu_widgets, 0x1B, -1);
    gui_set_page_root(0xF, cheat_menu_widgets);
    gui_context_set_anim_frame(&cheat_menu_widgets, -1, ui_player_get_anim_frame(player));
    title = cheat_menu_prompt_text;
    fmt = cheat_menu_row_format;
    first_text = text_get(0x234F);
    b = text_get(0x2350);
    libc_sprintf(title, fmt, first_text, b);
    gui_element_set_text(ui_id_offset(&cheat_menu_widgets, 0xD), (u32)title);
    widget = ui_id_offset(&cheat_menu_widgets, 0xE);
    gui_element_set_text(widget, text_get(0x2355));
    widget = ui_id_offset(&cheat_menu_widgets, 0xC);
    gui_element_set_text(widget, text_get(0x2357));
    widget = ui_id_offset(&cheat_menu_widgets, 0xB);
    gui_element_set_text(widget, text_get(0x2356));
    if (cheat_menu_entries[0].locked == 0) {
        widget = ui_id_offset(&cheat_menu_widgets, 0xF);
        gui_element_set_text(widget, text_get(cheat_menu_entries[0].titleId));
    } else {
        widget = ui_id_offset(&cheat_menu_widgets, 0xF);
        gui_element_set_text(widget, text_get(0x16F));
    }
    list = &screen->list;
    ui_list_init_with_callback(list, screen->rows, 0xC, cheat_menu_draw_row, 0x1C, 1);
    group = screen->rows[0].group;
    row = screen->rows;

    gui_group_append_element(cheat_menu_widgets, list->element);
    ui_anim_set_rect_from_element(list, ui_id_offset(&cheat_menu_widgets, 5), 1);
    ui_anim_set_visible(list, 1);
    for (i = 0, locked = 1; i < 12; i++, group += 6, row++) {
        Item *item = &cheat_menu_entries[i];
        ui_list_insert_row(&screen->list, item, -1);
        item->row = row;
        libc_sprintf((s8 *)item->name, cheat_menu_requirement_format, item->requirement);
        if (skill_point_completed_count() >= item->requirement && item->requirement != none) {
            item->locked = 0;
            widget = ui_id_offset(item->row->group, 3);
            gui_element_set_text(widget, text_get(item->descId));
            widget = ui_id_offset(item->row->group, 2);
            gui_element_set_text(widget, text_get(item->textIds[cheat_values[item->state]]));
            if (item->state == 2) {
                s32 r;
                s32 g;
                s32 bl;
                s32 on;

                r = ui_palette_get_color(first_player_color_cheat - 1, 1);
                g = ui_palette_get_color(first_player_color_cheat - 1, 0);
                bl = ui_palette_get_color(first_player_color_cheat - 1, 2);
                gui_element_set_corner_colors(ui_id_offset(item->row->group, 9), r, g, g, bl);
                r = ui_palette_get_color(second_player_color_cheat - 1, 1);
                g = ui_palette_get_color(second_player_color_cheat - 1, 0);
                bl = ui_palette_get_color(second_player_color_cheat - 1, 2);
                gui_element_set_corner_colors(ui_id_offset(item->row->group, 6), r, g, g, bl);
                on = first_player_color_cheat == 0;
                if (is_online_game == 0 && D_0021EDD8 == 1) {
                    if (second_player_color_cheat != 0) {
                        on = 0;
                    }
                }
                gui_element_set_visible(ui_id_offset(item->row->group, 2), on);
                gui_element_set_visible(ui_id_offset(item->row->group, 7), on ^ 1);
                cell = ui_id_offset(item->row->group, 4);
                flag = 0;
                if (on == 0) {
                    if (is_online_game == 0) {
                        same = D_0021EDD8 == 1;
                        flag = same;
                    }
                }
                gui_element_set_visible(cell, flag);
            }
        } else if (item->requirement != none) {
            widget = ui_id_offset(item->row->group, 3);
            gui_element_set_text(widget, text_get(0x16F));
            gui_element_set_text(ui_id_offset(item->row->group, 2), (u32)item->name);
            item->locked = locked;
            cheat_values[item->state] = 0;
        } else if (bonus_goal_count_earned() >= 6) {
            widget = ui_id_offset(item->row->group, 3);
            gui_element_set_text(widget, text_get(item->descId));
            widget = ui_id_offset(item->row->group, 2);
            gui_element_set_text(widget, text_get(item->textIds[cheat_values[item->state]]));
            item->locked = 0;
        } else {
            widget = ui_id_offset(group, 3);
            gui_element_set_text(widget, text_get(0x16F));
            widget = ui_id_offset(item->row->group, 2);
            gui_element_set_text(widget, text_get(0x328F));
            item->locked = locked;
            cheat_values[item->state] = 0;
        }
    }
}
