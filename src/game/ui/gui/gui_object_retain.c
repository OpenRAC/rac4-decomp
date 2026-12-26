#include "common.h"
#include "names/game.h"

/* Adds one to the reference count at the start of the object. */
void gui_object_retain(s32 *object) {
    *object += 1;
}
