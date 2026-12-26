#include "pal/l01_0046DD08.h"
#include "pal/object_data.h"
#include "names/levels.h"

/* Call the progress method with its actor, or return zero if no method table is set. */
f32 node_control_get_progress(void *object)
{
    const PalObject *entry = object;
    const PalObjectProgressState *state = (const PalObjectProgressState *)entry->data;

    if (state->methods != NULL) {
        return state->methods->get_progress(state->actor);
    }
    return 0.0f;
}
