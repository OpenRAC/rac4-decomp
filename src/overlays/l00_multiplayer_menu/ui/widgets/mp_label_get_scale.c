#include "common.h"
#include "names/levels.h"

// Return the float +0x1C of the object `gui_element_find_level` finds for +0x14.

typedef struct GuiElement {
    char _p0[0x1C];
    f32 scale;
} GuiElement;

typedef struct MpLabel {
    char _p0[0x14];
    s32 element;
} MpLabel;

extern GuiElement *gui_element_find_level(s32 arg0);

/* Returns the scale of the label element. */
f32 mp_label_get_scale(MpLabel *label) {
    return gui_element_find_level(label->element)->scale;
}
