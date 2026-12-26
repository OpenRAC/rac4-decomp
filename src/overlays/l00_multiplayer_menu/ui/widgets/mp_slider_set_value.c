#include "common.h"
#include "names/levels.h"

// Store value clamped to [+0x74, +0x78] at +0x70.

typedef struct MpSlider {
    char _p0[0x70];
    s32 value;
    s32 min_value;
    s32 max_value;
} MpSlider;

/* Stores the value clamped to the range. */
void mp_slider_set_value(MpSlider *slider, s32 value) {
    if (value > slider->max_value) {
        value = slider->max_value;
    }
    if (value < slider->min_value) {
        value = slider->min_value;
    }
    slider->value = value;
}
