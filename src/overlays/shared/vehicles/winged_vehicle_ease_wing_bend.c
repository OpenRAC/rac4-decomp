/* cflags: -ffast-math */
#include "common.h"
#include "names/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Moves *val towards target (at most 1.0): when it is within 0.005 it snaps, otherwise it moves
// up by 10 % of the gap (at least 0.005) or down by 5 % of it (at least 0.005). Built with
// -ffast-math, as src/pal/game/ui/gui/gui_clip_get_screen_bounds.c, for retail's min.s/max.s.
void winged_vehicle_ease_wing_bend(f32 *val, f32 target) {
    f32 cur;

    target = MIN(target, 1.0f);
    cur = *val;
    if (cur < target) {
        if (target - cur <= 0.005f) {
            *val = target;
            return;
        }
        *val = cur + MAX((target - cur) * 0.1f, 0.005f);
    } else {
        if (cur - target <= 0.005f) {
            *val = target;
            return;
        }
        *val = cur + MIN((target - cur) * 0.05f, -0.005f);
    }
}
