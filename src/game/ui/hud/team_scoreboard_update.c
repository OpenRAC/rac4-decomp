#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void team_scoreboard_rebuild_if_changed(void);
extern void team_scoreboard_redraw(void);
extern void team_scoreboard_update_icon_colors(void);
extern void gui_id_base_clear(void *);
typedef struct TeamScoreboardState { u8 pad0[4]; s32 state; u8 needs_refresh; } TeamScoreboardState;
extern TeamScoreboardState team_scoreboard_state_short;

/* Per-frame update of the team scoreboard: handles its open and close state and refreshes its
   contents. */
void team_scoreboard_update(void *descriptor) {
    switch (team_scoreboard_state_short.state) {
    case 0:
        break;
    case 1:
        team_scoreboard_state_short.state = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    }
    team_scoreboard_rebuild_if_changed();
    if (team_scoreboard_state_short.needs_refresh)
        team_scoreboard_redraw();
    team_scoreboard_update_icon_colors();
}
