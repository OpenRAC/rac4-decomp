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
    s32 f2C;
} List;

typedef struct {
    char pad0[0x18];
    Row rows[12];
    List list;
    char pad168[0x3C];
} Screen;

extern s32 libc_sprintf(s8 *, s8 *, ...);
extern s32 text_get(s32);
extern s32 func_00497848(s32);
extern u32 func_00498918(s32, s32);
extern void func_004A0BE8(void *, s32);
extern void func_004A0BF0(void *, s32, s32);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 challenge_completed_count(void);
extern s32 func_004FD198(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00501730(s32 *, s32, f32);
extern s32 gui_element_set_visible(s32, s64);
extern s32 gui_element_set_text(s32, u32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32, s32);
extern s32 gui_group_append_element(s32, s32);
extern void func_004D0A00(void);
extern s32 D_002219A0;
extern u8 cheat_values[2];
extern u8 D_0021DE32;
extern u8 D_0021DE33;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern s8 D_0021FAF0[];
extern s8 D_0021FAF8[];
extern s8 D_0031A930[];
extern Screen cheat_menu_screens[];
extern Item D_003D95C8[];

/* Builds the twelve-row cheat menu: headings, then per option its name and value, or a locked
   placeholder and the requirement, plus the two color swatches of option 2. */
void func_004D0EA8(void) {
    s32 player = gui_context_current();
    Screen *screen = &cheat_menu_screens[player];
    s32 first_text;
    s32 b;
    s32 widget;
    s32 i;
    s32 same;
    s64 flag;
    s32 cell;
    List *list;
    Row *row;
    s32 *group;
    s8 *title;
    s8 *fmt;
    s32 locked;
    s32 none = -1;

    func_00501638(&D_002219A0, 0x1B, -1);
    func_00505B70(0xF, D_002219A0);
    func_00501730(&D_002219A0, -1, func_00497848(player));
    title = D_0031A930;
    fmt = D_0021FAF0;
    first_text = text_get(0x234F);
    b = text_get(0x2350);
    libc_sprintf(title, fmt, first_text, b);
    gui_element_set_text(ui_id_offset(&D_002219A0, 0xD), (u32)title);
    widget = ui_id_offset(&D_002219A0, 0xE);
    gui_element_set_text(widget, text_get(0x2355));
    widget = ui_id_offset(&D_002219A0, 0xC);
    gui_element_set_text(widget, text_get(0x2357));
    widget = ui_id_offset(&D_002219A0, 0xB);
    gui_element_set_text(widget, text_get(0x2356));
    if (D_003D95C8[0].locked == 0) {
        widget = ui_id_offset(&D_002219A0, 0xF);
        gui_element_set_text(widget, text_get(D_003D95C8[0].titleId));
    } else {
        widget = ui_id_offset(&D_002219A0, 0xF);
        gui_element_set_text(widget, text_get(0x16F));
    }
    list = &screen->list;
    func_004A1140(list, screen->rows, 0xC, func_004D0A00, 0x1C, 1);
    group = screen->rows[0].group;
    row = screen->rows;

    gui_group_append_element(D_002219A0, list->f2C);
    func_004A0BF0(list, ui_id_offset(&D_002219A0, 5), 1);
    func_004A0BE8(list, 1);
    for (i = 0, locked = 1; i < 12; i++, group += 6, row++) {
        Item *item = &D_003D95C8[i];
        ui_list_insert_row(&screen->list, item, -1);
        item->row = row;
        libc_sprintf((s8 *)item->name, D_0021FAF8, item->requirement);
        if (challenge_completed_count() >= item->requirement && item->requirement != none) {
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

                r = func_00498918(D_0021DE32 - 1, 1);
                g = func_00498918(D_0021DE32 - 1, 0);
                bl = func_00498918(D_0021DE32 - 1, 2);
                gui_element_set_corner_colors(ui_id_offset(item->row->group, 9), r, g, g, bl);
                r = func_00498918(D_0021DE33 - 1, 1);
                g = func_00498918(D_0021DE33 - 1, 0);
                bl = func_00498918(D_0021DE33 - 1, 2);
                gui_element_set_corner_colors(ui_id_offset(item->row->group, 6), r, g, g, bl);
                on = D_0021DE32 == 0;
                if (is_online_game == 0 && D_0021EDD8 == 1) {
                    if (D_0021DE33 != 0) {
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
        } else if (func_004FD198() >= 6) {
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
