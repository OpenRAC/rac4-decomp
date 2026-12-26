#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 ui_ranked_list_get_count(void);
extern s32 func_00498D90(void);
extern void ranked_scoreboard_show_rows(void);
extern void ranked_scoreboard_update_clock(void);
extern void gui_context_set_anim_frame(s32 *group, s32 a, f32 value);
typedef struct RankedScoreboardState {
    int f0, f4, f8;
    char p[0x2C];
    unsigned char f38;
} RankedScoreboardState;
extern RankedScoreboardState ranked_scoreboard_state[];
extern s32 ranked_scoreboard_widgets_short;

/* When the ranked list is ready, rebuilds the layout if the number of rows (at most 4) changed,
   then updates the clock. */
void ranked_scoreboard_refresh(void)
{
    s32 row_count;

    if (func_00498D90() != 0) {
        ranked_scoreboard_state[0].f38 = 1;
        row_count = ui_ranked_list_get_count();
        if (!(row_count < 5))
            row_count = 4;
        if (row_count != ranked_scoreboard_state[0].f4) {
            gui_context_set_anim_frame(&ranked_scoreboard_widgets_short, -1, 0.0f);
            ranked_scoreboard_state[0].f4 = row_count;
            ranked_scoreboard_show_rows();
        }
        ranked_scoreboard_update_clock();
    }
}
