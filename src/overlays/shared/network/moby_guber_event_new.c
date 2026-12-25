#include "common.h"
#include "names/levels.h"

s32 func_00667008(s32);
s32 func_L00_006EBEA0(s32, s32, s32, s32);

/* Resolves the handle and, on success, creates an event on the result with the other three
   arguments; returns 0 otherwise. */
s32 moby_guber_event_new(s32 moby, s32 arg1, s32 arg2, s32 arg3) {
    s32 guber = func_00667008(moby);
    if (guber != 0) return func_L00_006EBEA0(guber, arg1, arg2, arg3);
    return 0;
}
