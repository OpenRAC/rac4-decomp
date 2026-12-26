#include "common.h"
#include "names/game.h"

extern s32 guber_event_find();

// Calls `guber_event_find` with the caller's two arguments and 0, and returns whether the result is nonzero.
s32 guber_event_exists(void *arg0, s32 arg1) {
    return guber_event_find(arg0, arg1, 0) != 0;
}
