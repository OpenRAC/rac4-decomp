#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern void moby_update_all(void);

/* Updates all mobys and counts the step in `game_frame_count`. */
void moby_update_step_mp(void) {
    moby_update_all();
    game_frame_count = game_frame_count + 1;
}
