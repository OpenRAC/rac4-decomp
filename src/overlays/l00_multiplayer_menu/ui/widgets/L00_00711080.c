#include "common.h"
#include "names/levels.h"

// Return the float +0x1C of the object `gui_element_find_level` finds for +0x14.

typedef struct Type2 {
    char _p0[0x1C];
    f32 f1C;
} Type2;

typedef struct Type1 {
    char _p0[0x14];
    s32 f14;
} Type1;

extern Type2 *gui_element_find_level(s32 arg0);

/* Returns the scale of the label element. */
f32 func_L00_00711080(Type1 *label) {
    return gui_element_find_level(label->f14)->f1C;
}
