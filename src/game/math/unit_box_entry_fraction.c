/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

/* For a point outside the box from -1 to 1 on each axis, returns how far along the way to the
   origin it must go to get inside; 0 for a point inside. */
f32 unit_box_entry_fraction(f32 *point) {
    f32 fraction = 0.0f;
    s32 i;
    for (i = 2; i >= 0; i--, point++) {
        f32 component = *point;
        f32 neg_v = -component;
        f32 d;
        if (component < 0.0f) {
            if (component < -1.0f) {
                d = (-1.0f - component) / neg_v;
            } else {
                d = 0.0f;
            }
        } else {
            if (component > 1.0f) {
                d = (1.0f - component) / neg_v;
            } else {
                d = 0.0f;
            }
        }
        if (fraction < d) {
            fraction = d;
        }
    }
    return fraction;
}
