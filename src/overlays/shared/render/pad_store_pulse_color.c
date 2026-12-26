/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct PadMoby PadMoby;
struct PadMoby {
    char _p0[0x60];
    s32 tint_color;
};

s32 color_pulse_step(s32, s32, s32);

/* Stores the result of one color pulse step in the word at +0x60 of the object. */
void pad_store_pulse_color(PadMoby *object, s32 phase, s32 color_a, s32 color_b) {
    object->tint_color = color_pulse_step(phase, color_a, color_b);
}
