#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0;
    s32 selected;
    s32 unk8;
    s32 last_unlocked;
    s32 unk10;
    u32 unk14;
    u32 unk18;
} DifficultyMenu;

typedef struct {
    u8 pad[0x3C];
    s32 unk3C;
} Type2;

extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void ui_box_show(s32 kind, s32 index);
extern void ui_box_set_corners(s32 arg0, s32 arg1, s32 arg2);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_window_show(s32 player, s32 slot);
extern void ui_window_attach(s32 arg0, s32 arg1, s32 arg2);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void difficulty_menu_gray_row(s32);
extern void difficulty_menu_highlight_row(s32);
extern void difficulty_menu_init_gui(void);
extern void gui_element_set_visible(s32, s32);
extern s32 gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_image_set_source(u32 id, u32 value);

s32 difficulty_menu_initial_choice = 0;
extern s32 memcard_state[][8];
extern s32 D_003D2A64[];
extern s32 difficulty_menu_row_widgets[5][5];
extern char D_001CDAC0[];
extern s32 difficulty_menu_gui;
extern DifficultyMenu difficulty_menu_screens[];

/* Builds the difficulty screen: clamps the starting row to 0..4, greys out the last row unless a
   save slot qualifies, loads pictures and shows one to five icons per row. */
void difficulty_menu_init(void) {
    s32 player;
    DifficultyMenu *s;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 tmp;

    player = gui_context_current();
    s = &difficulty_menu_screens[player];
    if (difficulty_menu_initial_choice >= 5) {
        difficulty_menu_initial_choice = 4;
    }
    if (difficulty_menu_initial_choice < 0) {
        difficulty_menu_initial_choice = 0;
    }
    s->selected = difficulty_menu_initial_choice;
    s->unk0 = 1;
    s->last_unlocked = 0;
    for (k = 0; k < 4; k++) {
        if (memcard_state[k][15] > 0) {
            s->last_unlocked = 1;
            break;
        }
    }
    if (s->selected >= 4) {
        s->last_unlocked = 1;
    }
    difficulty_menu_init_gui();
    ui_window_attach(player, 1, difficulty_menu_gui);
    ui_window_set_rect_from_element(player, 1, ui_id_offset(&difficulty_menu_gui, 4));
    ui_window_show(player, 1);
    tmp = difficulty_menu_gui;
    ui_box_attach_before(player, 3, tmp, ui_id_offset(&difficulty_menu_gui, 4), 0);
    ui_box_set_corners(player, 3, 1);
    ui_box_show(player, 3);
    for (i = 0; i < 5; i++) {
        difficulty_menu_gray_row(i);
    }
    difficulty_menu_highlight_row(s->selected);
    if (s->last_unlocked == 0) {
        gui_element_set_color(ui_id_offset(&difficulty_menu_gui, D_003D2A64[0]), 0x80404040);
        for (i = 0; i < 5; i++) {
            gui_element_set_color(ui_id_offset(&difficulty_menu_gui, difficulty_menu_row_widgets[4][i]), 0x80404040);
        }
    }
    s->unk14 = asset_cache_request(D_001CDAC0, -1);
    gui_element_set_image_index(ui_id_offset(&difficulty_menu_gui, 3), 1);
    gui_image_set_source(ui_id_offset(&difficulty_menu_gui, 3), s->unk14);
    s->unk18 = asset_cache_request(D_001CDAC0 - 8, -1);
    gui_element_set_image_index(ui_id_offset(&difficulty_menu_gui, 2), 1);
    gui_image_set_source(ui_id_offset(&difficulty_menu_gui, 0xE), s->unk18);
    for (m = 0; m < 5; m++) {
        for (j = 0; j < 5; j++) {
            if (j <= m) {
                gui_element_set_image_index(ui_id_offset(&difficulty_menu_gui, difficulty_menu_row_widgets[m][j]), 0x7546);
            } else {
                gui_element_set_visible(ui_id_offset(&difficulty_menu_gui, difficulty_menu_row_widgets[m][j]), 0);
            }
        }
    }
    s->unk8 = 1;
}
