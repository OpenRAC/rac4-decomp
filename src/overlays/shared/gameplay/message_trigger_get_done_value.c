#include "common.h"
#include "names/levels.h"

s32 message_trigger_is_done(u8 *a0);

/* Returns 1.0 when the trigger's done test passes, else 0.0. */
f32 message_trigger_get_done_value(u8 *a0) {
    if (!message_trigger_is_done(a0)) {
        return 0.0f;
    }
    return 1.0f;
}
