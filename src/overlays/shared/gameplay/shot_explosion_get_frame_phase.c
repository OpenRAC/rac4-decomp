#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 shot_explosion_frame_phase;

/* Returns the byte `shot_explosion_frame_phase`. */
u8 shot_explosion_get_frame_phase(void) {
    return shot_explosion_frame_phase;
}
