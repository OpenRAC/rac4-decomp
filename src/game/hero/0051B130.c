#include "common.h"

/* Returns 1 when the value at 0x658 is above frame by no more than the step at 0x65C, that is,
   the animation has probably just passed that frame. */
s32 func_0051B130(void *hero, f32 frame) {
    f32 current;
    s32 passed;

    current = *(f32 *)((char *)hero + 0x658);
    passed = 0;
    if (frame < current) {
        passed = 1;
        if (!((current - frame) <= *(f32 *)((char *)hero + 0x65C))) {
            passed = 0;
        }
    }
    return passed;
}
