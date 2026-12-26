#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32 handle, f32 a, f32 b);
extern s32 gui_element_get_position(s32 handle, float *a, float *b);
extern s32 gui_element_get_size(s32 handle, float *a, float *b);
extern s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 gui_element_get_rect(u32 id, s32 a, s32 b, s32 c, s32 d);

extern s32 team_scoreboard_widgets_short;
extern s32 team_scoreboard_row_count[];

/* Moves element 0x22 down and stretches element 2 by the height of element 3 times the row count
   in D_003095C0. */
void team_scoreboard_layout(void) {
    f32 x0, y0;
    f32 x1, y1;
    f32 x2, y2, w2, h2;
    f32 extra_height;

    gui_element_get_size(ui_id_offset(&team_scoreboard_widgets_short, 3), &x0, &y0);
    extra_height = (f32)team_scoreboard_row_count[0] * y0;
    gui_element_get_position(ui_id_offset(&team_scoreboard_widgets_short, 0x22), &x1, &y1);
    gui_element_set_position(ui_id_offset(&team_scoreboard_widgets_short, 0x22), x1, y1 + extra_height);
    gui_element_get_rect(ui_id_offset(&team_scoreboard_widgets_short, 2), (s32)&x2, (s32)&y2, (s32)&w2, (s32)&h2);
    gui_element_set_rect_corners(ui_id_offset(&team_scoreboard_widgets_short, 2), x2, y2, w2, h2 + extra_height);
}
