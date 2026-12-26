#include "common.h"
#include "names/pal/levels.h"

typedef struct NumericControl {
    u8 opaque[0x70];
    s32 value;
    s32 minimum;
    s32 maximum;
    s32 step;
} NumericControl;

extern s32 mp_menu_play_sound(s32 identifier);

/* Steps the value by the step on left, right or cross within the range, playing sound 4 at a
   limit and 6 otherwise; returns 1 if handled. */
s32 mp_slider_input(NumericControl *slider, s32 event)
{
    s32 handled = 0;
    s32 changed = 0;
    s32 value;
    s32 proposed;

    if (event == 4 || event == 7) {
        slider->value = (s32)((u32)slider->value + (u32)slider->step);
        handled = 1;
        changed = 1;
    } else if (event == 3) {
        slider->value = (s32)((u32)slider->value - (u32)slider->step);
        handled = 1;
        changed = 1;
    }
    proposed = slider->value;
    value = proposed > slider->maximum ? slider->maximum : proposed;
    value = value < slider->minimum ? slider->minimum : value;
    slider->value = value;
    if (changed) {
        if (value != proposed) {
            mp_menu_play_sound(4);
        } else {
            mp_menu_play_sound(6);
        }
    }
    return handled;
}
