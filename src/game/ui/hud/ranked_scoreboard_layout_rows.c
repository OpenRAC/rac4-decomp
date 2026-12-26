#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_position(s32, f32, f32);
extern void gui_element_get_position(s32, void *, f32 *);
extern void gui_element_get_size(s32, f32 *, f32 *);
extern s32 gui_element_set_rect_corners(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);
extern s32 ranked_scoreboard_widgets;
extern s32 ranked_scoreboard_row_count[];

/* Moves element 0x1C down and stretches element 1 by one row height for each row after the
   first. */
void ranked_scoreboard_layout_rows(void) {
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 extra_height;

    gui_element_get_size(ui_id_offset(&ranked_scoreboard_widgets, 3), &sp0, &sp4);
    extra_height = sp4 * (f32)(ranked_scoreboard_row_count[0] - 1);
    gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1C), &sp8, &spC);
    gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1C), sp8, spC + extra_height);
    gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 1), &sp10, &sp14, &sp18, &sp1C);
    gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, 1), sp10, sp14, sp18, sp1C + extra_height);
}
