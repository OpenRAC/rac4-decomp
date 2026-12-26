#include "pal/menu_context.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern s32 team_scoreboard_row_count[];
extern s32 gui_element_set_position(s32 handle, f32 x, f32 y);
extern s32 gui_element_get_position(s32 handle, f32 *x, f32 *y);
extern s32 gui_element_get_size(s32 handle, f32 *x, f32 *y);
extern s32 gui_element_set_rect_corners_pal(u32 handle, f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 gui_element_get_rect(u32 handle, s32 x1, s32 y1, s32 x2, s32 y2);

void team_scoreboard_layout(void)
{
    f32 coordinates[4];
    f32 x1, y1, x2, y2;
    f32 offset;

    gui_element_get_size(ui_id_offset(&D_L00_002228A8, 3), &coordinates[0], &coordinates[1]);
    offset = (f32)team_scoreboard_row_count[0] * coordinates[1];
    gui_element_get_position(ui_id_offset(&D_L00_002228A8, 0x22), &coordinates[2], &coordinates[3]);
    gui_element_set_position(ui_id_offset(&D_L00_002228A8, 0x22), coordinates[2], coordinates[3] + offset);
    gui_element_get_rect(ui_id_offset(&D_L00_002228A8, 2), (s32)&x1, (s32)&y1, (s32)&x2, (s32)&y2);
    gui_element_set_rect_corners_pal(ui_id_offset(&D_L00_002228A8, 2), x1, y1, x2, y2 + offset);
}
