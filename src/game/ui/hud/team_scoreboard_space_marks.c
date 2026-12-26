/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 mark_element;
    s32 twin_element;
} ScoreboardMarkElements;

typedef struct {
    u8 pad0[0xC];
    s32 count;
} Scale;

extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_rect_corners(u32, f32, f32, f32, f32);
extern s32 gui_element_get_rect(s32, f32 *, f32 *, f32 *, f32 *);

extern s32 team_scoreboard_widgets[2];
extern Scale team_scoreboard_state;
extern ScoreboardMarkElements team_scoreboard_mark_elements[];

/* Spreads the pairs of marks of a bar evenly over its length. */
void team_scoreboard_space_marks(void) {
    f32 left, y, right, x2, y2;
    f32 step, start, end;
    s32 i;
    s32 *mark, *twin;

    gui_element_get_rect(ui_id_offset(team_scoreboard_widgets, 3), &left, &y, &right, &y);
    step = (right - left - (team_scoreboard_state.count - 1) * 0.0078125f) / team_scoreboard_state.count;
    for (i = 0; i < team_scoreboard_state.count; i++) {
        ScoreboardMarkElements *ticks = team_scoreboard_mark_elements;

        mark = &ticks->mark_element + i * 3;
        gui_element_get_rect(ui_id_offset(team_scoreboard_widgets, *mark), &y, &x2, &y, &y2);
        start = left + step * i + i * 0.0078125f + -0.001f;
        end = start + step + -0.001f;
        gui_element_set_rect_corners(ui_id_offset(team_scoreboard_widgets, *mark), start, x2, end, y2);
        twin = &team_scoreboard_mark_elements[i].twin_element;
        gui_element_get_rect(ui_id_offset(team_scoreboard_widgets, *twin), &y, &x2, &y, &y2);
        start += 0.0029062498f;
        end -= 0.00490625f;
        gui_element_set_rect_corners(ui_id_offset(team_scoreboard_widgets, *twin), start, x2, end, y2);
    }
}
