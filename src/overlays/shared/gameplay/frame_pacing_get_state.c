#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 frame_pacing_state;

/* Returns the global word `frame_pacing_state`. */
s32 frame_pacing_get_state(void) {
    return frame_pacing_state;
}
