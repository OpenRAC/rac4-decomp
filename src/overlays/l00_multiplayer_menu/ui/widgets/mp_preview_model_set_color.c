#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"



s32 func_L00_005DF120(s32);
s32 func_L00_005F4648(s32, s32);
extern s32 mp_preview_color_indices_view[];



/* Stores the slot's value and applies it to its model if one exists. */
void mp_preview_model_set_color(s32 value, s32 slot) {
    s32 temp_a0;

    temp_a0 = func_L00_005DF120(slot);
    mp_preview_color_indices_view[slot] = value;
    if (temp_a0 != 0) {
        func_L00_005F4648(temp_a0, value);
    }
}
