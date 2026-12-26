#include "common.h"
#include "names/levels.h"
extern s32 sign_marker_is_enabled();
/* Returns 1.0 when a state check on the object passes and 0.0 otherwise. */
f32 target_objective_get_progress(void) {
    if (sign_marker_is_enabled()) return 1.0f;
    return 0.0f;
}
