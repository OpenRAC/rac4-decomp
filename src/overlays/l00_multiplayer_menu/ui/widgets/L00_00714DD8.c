#include "common.h"

// Store value clamped to [+0x74, +0x78] at +0x70.

typedef struct Type1 {
    char _p0[0x70];
    s32 f70;
    s32 f74;
    s32 f78;
} Type1;

/* Stores the value clamped to the range. */
void func_L00_00714DD8(Type1 *slider, s32 value) {
    if (value > slider->f78) {
        value = slider->f78;
    }
    if (value < slider->f74) {
        value = slider->f74;
    }
    slider->f70 = value;
}
