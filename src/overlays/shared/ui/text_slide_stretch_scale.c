#include "common.h"
#include "names/levels.h"
/* Returns 1.3 at t = 0 falling linearly to 1.0 at t = 1; used as a scale of a sliding text line. */
f32 text_slide_stretch_scale(f32 t) {
    return ((1.0f - t) * 0.3f) + 1.0f;
}
