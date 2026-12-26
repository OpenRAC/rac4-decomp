/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* A line of the shop's list: what is for sale, what it costs and what can be chosen. */
typedef struct Item {
    s32 index;
    u8 locked;
    u8 pad5[3];
    s32 count;
    s32 name;
    s32 hint;
    s32 price;
    s32 pad18;
    s32 choices[21];
    struct Row *row;
    char text[4];
} Item;

typedef struct Row {
    s32 item;
    s32 handle;
    u8 pad8[0x18 - 8];
} Row;

typedef struct {
    u8 pad0[0x2C];
    s32 handle;
    u8 pad30[0x6C - 0x30];
} List;

typedef struct {
    s32 phase;
    u8 pad4[4];
    u32 flags;
    u8 padC[0x18 - 0xC];
    Row rows[12];
    List list;
} State;

typedef void (*Renderer)(List *, Row *, s32);

extern State D_0031A960[];
extern s32 cheat_menu_widgets;
extern char cheat_menu_prompt_text[];
extern char cheat_menu_row_format[];
extern char cheat_menu_requirement_format[];
extern Item cheat_menu_entries[];
extern u8 cheat_values[8];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern s32 ui_player_get_anim_frame(s32);
extern u32 ui_palette_get_color(s32, s32);
extern void ui_anim_set_visible(List *, s32);
extern void ui_anim_set_rect_from_element(List *, s32, s32);
extern void ui_list_init_with_callback(List *, Row *, s32, Renderer, s32, s32);
extern void ui_list_insert_row_pal(List *, Item *, s32);
extern s32 ui_id_offset_pal(s32 *, s32);
extern void cheat_menu_draw_row(List *, Row *, s32);
extern s32 skill_point_completed_count(void);
extern s32 bonus_goal_count_earned(void);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_context_set_anim_frame(s32 *, s32, f32);
extern s32 gui_element_set_visible(s32, s64);
extern s32 gui_element_set_text(s32, const char *);
extern void gui_element_set_color(s32, u32);
extern s32 gui_element_set_corner_colors(s32, s32, s32, s32, s32);
extern s32 gui_context_current_pal(void);
extern s32 gui_set_page_root(s32, s32);
extern s32 gui_group_append_element(s32, s32);

/* Sets up the list of twelve lines and puts it on the screen. */
static __inline__ void open_list(List *list, Row *rows) {
    ui_list_init_with_callback(list, rows, 12, cheat_menu_draw_row, 0x1C, 1);
    gui_group_append_element(cheat_menu_widgets, list->handle);
    ui_anim_set_rect_from_element(list, ui_id_offset_pal(&cheat_menu_widgets, 5), 1);
    ui_anim_set_visible(list, 1);
}

/* Opens the menu: loads its screen, sets the fixed texts and fills the twelve lines with name, choice and price. */
/* Whether part 4 of the row for item 2 is on. The 64-bit result gives the disc's copy of the comparison, as in src/game/save/004CA8E8.c. */
/* Whether part 4 of the line for item 2 is on. The 64-bit result makes the copy of the comparison, as in src/game/save/004CA8E8.c. */
static __inline__ s64 extra_on(s32 on) {
    s64 r = 0;
    if (!on && is_online_game == 0) {
        s32 one = D_0021EE58 == 1;

        r = one;
    }
    return r;
}

void cheat_menu_open(void)
{
    s32 player = gui_context_current_pal();
    State *state = &D_0031A960[player];
    s32 i;

    gui_layout_instantiate(&cheat_menu_widgets, 0x1B, -1);
    gui_set_page_root(0xF, cheat_menu_widgets);
    gui_context_set_anim_frame(&cheat_menu_widgets, -1, ui_player_get_anim_frame(player));
    libc_sprintf(cheat_menu_prompt_text, cheat_menu_row_format, text_get(0x234F), text_get(0x2350));
    gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xD), cheat_menu_prompt_text);
    gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xE), text_get(0x2355));
    gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xC), text_get(0x2357));
    gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xB), text_get(0x2356));
    if (!cheat_menu_entries[0].locked) {
        gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xF), text_get(cheat_menu_entries[0].hint));
    } else {
        gui_element_set_text(ui_id_offset_pal(&cheat_menu_widgets, 0xF), text_get(0x16F));
    }
    open_list(&state->list, state->rows);
    for (i = 0; i < 12; i++) {
        Item *item = &cheat_menu_entries[i];
        s32 flag;

        ui_list_insert_row_pal(&state->list, item, -1);
        item->row = &state->rows[i];
        libc_sprintf(item->text, cheat_menu_requirement_format, item->price);
        if (skill_point_completed_count() >= item->price && item->price != -1) {
            item->locked = 0;
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 3), text_get(item->name));
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 2), text_get(item->choices[cheat_values[item->index]]));
            if (item->index == 2) {
                s32 on;
                s32 a, b, c;

                a = ui_palette_get_color(cheat_values[2] - 1, 1);
                b = ui_palette_get_color(cheat_values[2] - 1, 0);
                c = ui_palette_get_color(cheat_values[2] - 1, 2);
                gui_element_set_corner_colors(ui_id_offset_pal(&item->row->handle, 9), a, b, b, c);
                a = ui_palette_get_color(cheat_values[3] - 1, 1);
                b = ui_palette_get_color(cheat_values[3] - 1, 0);
                c = ui_palette_get_color(cheat_values[3] - 1, 2);
                gui_element_set_corner_colors(ui_id_offset_pal(&item->row->handle, 6), a, b, b, c);
                on = cheat_values[2] == 0;
                if (is_online_game == 0 && D_0021EE58 == 1 && cheat_values[3]) {
                    on = 0;
                }
                gui_element_set_visible(ui_id_offset_pal(&item->row->handle, 2), on);
                gui_element_set_visible(ui_id_offset_pal(&item->row->handle, 7), on ^ 1);
                gui_element_set_visible(ui_id_offset_pal(&item->row->handle, 4), extra_on(on));
            } else if (item->index == 9 && is_online_game == 0 && D_0021EE58 == 1) {
                item->locked = 1;
                gui_element_set_color(ui_id_offset_pal(&item->row->handle, 3), 0x80404040);
                gui_element_set_color(ui_id_offset_pal(&item->row->handle, 2), 0x80404040);
            }
        } else if (item->price != -1) {
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 3), text_get(0x16F));
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 2), item->text);
            flag = 1;
            item->locked = flag;
            cheat_values[item->index] = 0;
        } else if (bonus_goal_count_earned() >= 6) {
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 3), text_get(item->name));
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 2), text_get(item->choices[cheat_values[item->index]]));
            item->locked = 0;
        } else {
            gui_element_set_text(ui_id_offset_pal(&state->rows[i].handle, 3), text_get(0x16F));
            gui_element_set_text(ui_id_offset_pal(&item->row->handle, 2), text_get(0x328F));
            flag = 1;
            item->locked = flag;
            cheat_values[item->index] = 0;
        }
    }
}
