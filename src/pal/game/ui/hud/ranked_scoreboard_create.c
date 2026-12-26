#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 ui_player_get_layout_ntsc(u32 index);
extern void gui_layout_instantiate(s32 *, s32, s32);
extern s32 gui_set_page_root_ntsc(s32 index, s32 handle);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_image_index(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_apply_anim_frame(u32 id, s32 enabled);
extern s32 gui_element_get_position(s32, f32 *, f32 *);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_text(u32, const char *);
extern void ranked_scoreboard_layout_rows(void);
extern void ranked_scoreboard_layout(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    void (*fC)(void);
    s32 label_element;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 layout_callback;
    s32 f10;
} RankedScoreboardState;

extern s32 ranked_scoreboard_widgets;
extern Type1 ranked_scoreboard_state[];
extern char D_00309770[][6];
extern f32 D_003D1C08[];
extern RankedScoreboardState ranked_scoreboard_row_widgets[];

/* Picks the screen handler by mode, then sets up the widgets 0x18 and 0x19 and the four labels */
void ranked_scoreboard_create(void)
{
    f32 pos[2];
    s32 mode;
    s32 i;

    mode = ui_player_get_layout_ntsc(0);
    switch (mode) {
    case 0:
    case 2:
        gui_layout_instantiate(&ranked_scoreboard_widgets, 0x15, -1);
        ranked_scoreboard_state[0].fC = ranked_scoreboard_layout_rows;
        ranked_scoreboard_state[0].label_element = 0;
        break;
    case 1:
    case 3:
    case 4:
        gui_layout_instantiate(&ranked_scoreboard_widgets, 0x16, -1);
        ranked_scoreboard_state[0].fC = ranked_scoreboard_layout;
        ranked_scoreboard_state[0].label_element = 4;
        break;
    }
    gui_set_page_root_ntsc(5, ranked_scoreboard_widgets);
    gui_element_set_image_index(ui_id_offset(&ranked_scoreboard_widgets, 0x18), 0x7586);
    gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, 0x18), 0);
    gui_element_apply_anim_frame(ui_id_offset(&ranked_scoreboard_widgets, 0x18), 1);
    gui_element_set_alignment_by_id(ui_id_offset(&ranked_scoreboard_widgets, 0x19), 1, 2);
    gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x19), &pos[0], &pos[1]);
    gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, 0x19), pos[0] + D_003D1C08[mode], pos[1]);
    gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, 0x19), 0);
    for (i = 0; i < 4; i++) {
        gui_element_set_text(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[i].f10), D_00309770[i]);
    }
}
