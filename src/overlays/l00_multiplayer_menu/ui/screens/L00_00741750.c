#include "common.h"

/* Sets the keyboard's flag that forces the basic key layout when it opens. */
void func_L00_00741750(void *keyboard, s8 enabled) {
    *(s8 *)((u8 *)keyboard + 616) = enabled;
}
