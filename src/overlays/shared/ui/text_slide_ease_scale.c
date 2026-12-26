/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

f32 func_L00_005BCE18(f32);

/* Returns the sine-like value of t times pi/2 from func_L00_005BCE18, or 0 when below 0.1; used
   as a scale of a sliding text line. */
f32 text_slide_ease_scale(f32 t) {
    f32 scale;

    scale = func_L00_005BCE18(t * 1.5707964f);
    if (scale < 0.1f) {
        scale = 0.0f;
    }
    return scale;
}
