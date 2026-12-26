#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x3C];
    f32 f3C;
    s32 f40;
} ProgressMoverVars;

typedef struct {
    u8 pad00[0x30];
    u8 update_distance;
    u8 pad31[0x7B];
    ProgressMoverVars *pvars;
} Moby;

/* Reset the status byte and initialize the two fields in the attached state. */
void progress_mover_reset(Moby *obj) {
    ProgressMoverVars *state = obj->pvars;

    obj->update_distance = 0xFF;
    state->f3C = -2.0f;
    state->f40 = -1;
}
