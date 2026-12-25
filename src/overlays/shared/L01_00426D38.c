#include "common.h"
#include "names/levels.h"

s32 moby_guber_event_find(void *, s32, s32);

// Return whether `moby_guber_event_find`(object, 0, 0) is nonzero.
s32 func_L01_00426D38(void *object) {
    return moby_guber_event_find(object, 0, 0) != 0;
}
