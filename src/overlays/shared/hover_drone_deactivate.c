#include "common.h"
#include "names/levels.h"

s32 hover_drone_die();

/* Forwards its argument to `hover_drone_die` with a second argument of 0 and returns the result. */
s32 hover_drone_deactivate(s32 a1) {
    return hover_drone_die(a1, 0);
}
