#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 transition_scene_end_count;

/* Returns the number of frames the transition scene has been past its end. */
s32 transition_scene_get_end_count(void) {
    return transition_scene_end_count;
}
