#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005BD860(s32 arg0);
extern s32 func_L00_005BDC90(s32 arg0, s32 arg1, f32 arg2);
extern s32 font_current;

/* Calls func_L00_005BDC90 with mode `font_current` temporarily set to 0 through func_L00_005BD860
   and returns its result. */
s32 mp_font_measure_in_default_font(s32 arg0, s32 arg1, f32 value) {
    s32 result;
    s32 saved;

    saved = font_current;
    func_L00_005BD860(0);
    result = func_L00_005BDC90(arg0, arg1, value);
    func_L00_005BD860(saved);
    return result;
}
