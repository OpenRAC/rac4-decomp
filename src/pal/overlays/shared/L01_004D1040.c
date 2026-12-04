#include "pal/l01_0046DD08.h"
#include "pal/object_data.h"

s32 func_L01_004D1040(void *object)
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
