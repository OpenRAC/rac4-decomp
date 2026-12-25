#include "common.h"
#include "names/game.h"

/* Takes one from the reference count unless it is zero and returns the count. */
s32 gui_object_release(s32 *object) {
    s32 count;

    count = *object;
    if (count != 0) {
        *object = count - 1;
    }
    return *object;
}
