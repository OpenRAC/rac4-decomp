/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x60];
    s32 f60;
};

s32 color_pulse_step(s32, s32, s32);

/* Stores the result of one color pulse step in the word at +0x60 of the object. */
void func_L01_005A0228(Type1 *object, s32 phase, s32 color_a, s32 color_b) {
    object->f60 = color_pulse_step(phase, color_a, color_b);
}
