#include "pal/l01_0046DD08.h"
#include "pal/object_data.h"
#include "names/pal/levels.h"

/* Returns 1 when the linked object's progress callback reports 1.0 or more, else 0. */
s32 node_control_is_complete(void *object)
{
    const PalObjectProgressState *state = (const PalObjectProgressState *)((PalObject *)object)->data;
    s32 result = 0;
    if (state != NULL) {
        const PalObjectProgressMethods *methods = state->methods;
        if (methods != NULL) {
            void *actor = state->actor;
            if (actor != NULL && 1.0f <= methods->get_progress(actor)) {
                result = 1;
            }
        }
    }
    return result;
}
