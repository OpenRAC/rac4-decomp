#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 ranked_scoreboard_widgets;
extern s32 ranked_scoreboard_row_widgets[];
extern s32 ranked_scoreboard_state[];

extern s32 ui_id_offset(s32 *group, s32 item);
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);
extern s32 gui_element_get_size(s32 handle, f32 *x, f32 *y);
extern s32 gui_element_get_rect(u32 handle, s32 x1, s32 y1, s32 x2, s32 y2);
extern s32 gui_element_set_visible(s32 handle, s32 enabled);
extern s32 gui_element_set_rect_corners(u32 handle, f32 x1, f32 y1, f32 x2, f32 y2);
extern void gui_element_set_fill_fraction(u32 first, u32 second, u32 third, f32 t, f32 m);

/* Lay out the player panels for the current player count. */
void ranked_scoreboard_layout(void)
{
    f32 size[4];
    f32 x1, y1, x2, y2;
    f32 x, y;
    f32 width;

    gui_element_get_size(ui_id_offset(&ranked_scoreboard_widgets, 3), &size[0], &size[1]);
    gui_element_get_size(ui_id_offset(&ranked_scoreboard_widgets, 0x1F), &size[2], &size[1]);
    width = size[0] + size[0] + size[2];
    gui_element_get_size(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[1]), &size[1], &size[3]);
    gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 1), (s32)&x1, (s32)&y1, (s32)&x2, (s32)&y2);
    if (ranked_scoreboard_state[1] > 0) {
        x1 -= width;
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1A), &x, &y);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1A), x - width, y);
    }
    if (ranked_scoreboard_state[1] >= 2) {
        x2 += width;
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1B), &x, &y);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1B), x + width, y);
    }
    gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, 1), x1, y1, x2, y2);
    gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, 0x1D), ranked_scoreboard_state[1] >= 3);
    gui_element_set_visible(ui_id_offset(&ranked_scoreboard_widgets, 0x1C), ranked_scoreboard_state[1] >= 4);
    switch (ranked_scoreboard_state[1]) {
    case 1:
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[1]), x1, y1, x2, y2);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), &size[1], &y);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1F), &x, &size[1]);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), x, y);
        break;
    case 2:
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[1]), x1, y1, x2, y2);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), &size[1], &y);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1F), &x, &size[1]);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), x, y);
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 0x22), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 0x23), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[6]), x1, y1, x2, y2);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[9]), &size[1], &y);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x20), &x, &size[1]);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[9]), x, y);
        break;
    case 3:
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 3), (s32)&x1, (s32)&y1, (s32)&size[1], (s32)&y2);
        gui_element_get_rect(ui_id_offset(&ranked_scoreboard_widgets, 0x21), (s32)&size[1], (s32)&size[1], (s32)&x2, (s32)&size[1]);
        gui_element_set_rect_corners(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[1]), x1, y1, x2, y2);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), &size[1], &y);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, 0x1F), &x, &size[1]);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[4]), x, y);
        gui_element_set_fill_fraction(ui_id_offset(&ranked_scoreboard_widgets, 0x22), ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[6]), 0,
                      1.0f, 0.0f);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[14]), &x, &y);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[9]), x, y);
        gui_element_set_fill_fraction(ui_id_offset(&ranked_scoreboard_widgets, 0x23), ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[11]), 0,
                      1.0f, 0.0f);
        gui_element_get_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[19]), &x, &y);
        gui_element_set_position(ui_id_offset(&ranked_scoreboard_widgets, ranked_scoreboard_row_widgets[14]), x, y);
        break;
    }
}
