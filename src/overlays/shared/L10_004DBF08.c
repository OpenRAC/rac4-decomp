#include "common.h"
#include "names/levels.h"
/* Donor: src/overlays/shared/target_objective_get_progress.c at 5c5ffde3. */

extern s32 hazard_emitter_is_open(void);

/* Converts the local predicate to zero or one as a float. */
f32 func_L10_004DBF08(void) {
    if (hazard_emitter_is_open()) return 1.0f;
    return 0.0f;
}
