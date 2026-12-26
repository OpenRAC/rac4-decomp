#include "common.h"
#include "names/levels.h"

extern s32 func_00611408();

// Calls func_00611408 with the caller's two arguments and 0, and returns whether the result is nonzero.
s32 guber_event_exists_l41(void *arg0, s32 arg1) {
    return func_00611408(arg0, arg1, 0) != 0;
}
