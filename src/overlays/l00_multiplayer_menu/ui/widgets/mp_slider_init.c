/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct MpSlider MpSlider;
typedef struct MpSliderDesc MpSliderDesc;
struct MpSlider {
    char _p0[0x5C];
    s32 bar_element;
    char _p60[0x10];
    s32 value;
    s32 min_value;
    s32 max_value;
    s32 step;
};
struct MpSliderDesc {
    char _p0[0x40];
    s32 bar_element;
    s32 value;
    s32 min_value;
    s32 max_value;
    s32 step;
};

void mp_widget_init();

/* Initializes the base widget and copies the bar element, value, minimum, maximum and step from
   the descriptor. */
void mp_slider_init(MpSlider *slider, MpSliderDesc *desc) {
    mp_widget_init();
    slider->bar_element = (s32) desc->bar_element;
    slider->value = (s32) desc->value;
    slider->min_value = (s32) desc->min_value;
    slider->max_value = (s32) desc->max_value;
    slider->step = (s32) desc->step;
}
