#include "common.h"
#include "names/game.h"

extern s8 D_00220975;

/* Stores a byte flag. */
void level_change_set_has_scene(s8 value) {
    D_00220975 = value;
}
