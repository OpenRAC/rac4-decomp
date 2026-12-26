#include "common.h"
#include "names/levels.h"

/* Stores a value in entry index of a word array. */
void mp_game_setting_value_set(s32 *values, s32 index, s32 value) {
    values += index;
    *values = value;
}
