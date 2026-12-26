#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p[0x158]; s32 f158; void (*f15C)(s32, s32, s32); s32 f160; s32 f164; s32 f168; s32 f16C; } E;
typedef struct { char _p[0x14]; s32 f14; char _p18[4]; } F;
extern E map_views[];
extern F map_marks[];
s32 gui_context_current(void);
void gui_element_set_visible(s32, s32);
void ui_state_set(E *, s32);
/* Ends a map selection: calls the confirm callback with the mark's data, or zero for a negative
   mark, then clears the selection and its labels. */
void map_selection_finish(s32 mark) {
    s32 player = gui_context_current();
    if (map_views[player].f15C != 0) {
        if (mark < 0) {
            map_views[player].f15C(player, 0, map_views[player].f168);
        } else {
            map_views[player].f15C(player, map_marks[mark].f14, map_views[player].f168);
        }
    }
    map_views[player].f158 = -1;
    map_views[player].f15C = 0;
    map_views[player].f160 = 0;
    map_views[player].f168 = 0;
    gui_element_set_visible(0x7000B, 0);
    gui_element_set_visible(0x7000C, 0);
    ui_state_set(&map_views[player], 7);
}
