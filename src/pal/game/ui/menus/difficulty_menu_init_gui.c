#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u32 unk14;
    u32 unk18;
} DifficultyMenuScreen;

typedef struct {
    s32 f0;
    s32 label_element;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 label_text;
} DifficultyMenuRow;

extern DifficultyMenuScreen difficulty_menu_screens[];
extern DifficultyMenuRow difficulty_menu_entries[];
extern s32 difficulty_menu_row_widgets[5][5];
extern s32 difficulty_menu_gui;

extern s32 gui_context_current(void);
extern void gui_layout_instantiate(s32 *slot, s32 arg1, s32 player);
extern s32 gui_set_page_root_ntsc(s32 index, s32 handle);
extern s32 ui_player_get_weapon_override_forward(u32 i);
extern void gui_context_set_anim_frame(s32 *slot, s32 player, f32 time);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32 id, const char *text);
extern const char *text_get(s32 id);
extern s32 gui_element_apply_anim_frame(u32 id, s32 enabled);
extern s32 gui_text_box_set_options(u32 id, s32 f4, s32 f20, s32 f8, s32 f10, s32 f40, s32 f80, s32 f100, u8 f200);
extern s32 gui_text_box_set_scroll(u32 id, s32 a, s32 b, f32 value);

/* Builds menu 0x38: texts of elements 6-8, per row a label text and five enabled elements, row 4 label by unkC, element 5. */
void difficulty_menu_init_gui(void)
{
    s32 i;
    s32 j;
    s32 player = gui_context_current();
    DifficultyMenuScreen *e = &difficulty_menu_screens[player];
    DifficultyMenuRow *tbl;
    s32 *ids;
    s32 *texts;
    s32 *row;

    gui_layout_instantiate(&difficulty_menu_gui, 0x38, -1);
    gui_set_page_root_ntsc(0x11, difficulty_menu_gui);
    gui_context_set_anim_frame(&difficulty_menu_gui, -1, ui_player_get_weapon_override_forward(player));
    gui_element_set_text(ui_id_offset(&difficulty_menu_gui, 6), 0);
    gui_element_set_text(ui_id_offset(&difficulty_menu_gui, 7), text_get(0x177));
    gui_element_set_text(ui_id_offset(&difficulty_menu_gui, 8), text_get(0x3782));
    tbl = difficulty_menu_entries;
    texts = &tbl->label_text;
    ids = &tbl->label_element;
    for (i = 0; i < 5; i++) {
        row = difficulty_menu_row_widgets[i];
        gui_element_set_text(ui_id_offset(&difficulty_menu_gui, ids[i * 6]), text_get(texts[i * 6]));
        for (j = 0; j < 5; j++) {
            gui_element_apply_anim_frame(ui_id_offset(&difficulty_menu_gui, *row++), 1);
        }
        if (i == 4) {
            if (e->unkC != 0) {
                gui_element_set_text(ui_id_offset(&difficulty_menu_gui, tbl[4].label_element), text_get(tbl[4].label_text));
            } else {
                gui_element_set_text(ui_id_offset(&difficulty_menu_gui, tbl[4].label_element), text_get(0x16F));
            }
        }
    }
    gui_text_box_set_options(ui_id_offset(&difficulty_menu_gui, 5), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_apply_anim_frame(ui_id_offset(&difficulty_menu_gui, 5), 1);
    gui_text_box_set_scroll(ui_id_offset(&difficulty_menu_gui, 5), 0xB4, 0xA, 0.00031f);
}
