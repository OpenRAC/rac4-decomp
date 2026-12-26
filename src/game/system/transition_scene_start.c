#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void level_header_load_entry(s32 arg0);
extern void transition_scene_load_tracks(void);
extern u32 level_change_state_short[];

/* Starts a transition scene: loads its data, stores its header index and loads the first level
   header. */
void transition_scene_start(s32 header_index) {
    transition_scene_load_tracks();
    level_change_state_short[5] = header_index;
    level_change_state_short[6] = 0;
    level_header_load_entry(0);
}
