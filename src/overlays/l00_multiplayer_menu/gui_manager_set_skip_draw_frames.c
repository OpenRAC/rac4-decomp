#include "common.h"
#include "names/levels.h"

// Store value at +0x2670 of *object when it is not negative.

typedef struct Type2 {
    char _p0[0x2670];
    s32 skip_draw_frames;
} Type2;

/* Sets the field at +0x2670 of the object `object` points to, unless the value is negative. */
void gui_manager_set_skip_draw_frames(Type2 **object, s32 value) {
    if (value >= 0) {
        (*object)->skip_draw_frames = value;
    }
}
