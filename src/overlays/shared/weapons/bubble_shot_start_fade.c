#include "common.h"
#include "names/levels.h"

void func_00591BD8(void *, s32, s32);

// Move the object to state 7 (-1).
void bubble_shot_start_fade(void *object) {
    func_00591BD8(object, 7, -1);
}
