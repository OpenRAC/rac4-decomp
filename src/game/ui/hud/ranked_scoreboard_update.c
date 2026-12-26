#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void gui_id_base_clear(void *);
extern void ranked_scoreboard_refresh(void);
extern void ranked_scoreboard_redraw(void);
typedef struct RankedScoreboardState {
    char pad[8];
    s32 state;
    char padC[0x2C];
    u8 needs_refresh;
} RankedScoreboardState;
extern RankedScoreboardState ranked_scoreboard_state[];

/* Process descriptor state and any deferred refresh. */
void ranked_scoreboard_update(void *descriptor)
{
    switch (ranked_scoreboard_state[0].state) {
    case 0:
        break;
    case 1:
        ranked_scoreboard_state[0].state = 0;
        break;
    case 2:
        gui_id_base_clear(descriptor);
        break;
    }
    ranked_scoreboard_refresh();
    if (ranked_scoreboard_state[0].needs_refresh)
        ranked_scoreboard_redraw();
}
