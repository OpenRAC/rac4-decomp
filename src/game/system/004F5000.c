#include "common.h"
#include "names/game_data.h"

extern s32 transition_scene_end_count;

/* Returns the number of frames the transition scene has been past its end. */
s32 func_004F5000(void) {
    return transition_scene_end_count;
}
