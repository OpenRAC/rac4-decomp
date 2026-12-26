#include "common.h"
#include "names/levels.h"

// Return func_L00_0066D468(arg0, arg1, 0) after calling func_L00_0066B1A8 twice.

extern s32 func_L00_0066D468(s32 arg0, s32 arg1, s32 arg2);
extern void func_L00_0066B1A8();

/* Calls func_L00_0066D468 with the two arguments and 0, then func_L00_0066B1A8 twice, and
   returns the first result. */
s32 mp_menu_play_sound_cue(s32 arg0, s32 arg1) {
    s32 r = func_L00_0066D468(arg0, arg1, 0);

    func_L00_0066B1A8();
    func_L00_0066B1A8();
    return r;
}
