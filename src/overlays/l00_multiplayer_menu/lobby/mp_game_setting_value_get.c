#include "common.h"
#include "names/levels.h"

/* Returns entry index of a word array. */
s32 mp_game_setting_value_get(s32 *values, s32 index) {
    values += index;
    return *values;
}
