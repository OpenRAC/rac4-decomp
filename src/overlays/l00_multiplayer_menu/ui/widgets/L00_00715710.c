#include "common.h"
#include "names/level_00.h"

extern u8 mp_text_box_vtable[];
s32 func_L00_00710750();
s32 func_L00_00715788();

/* Constructs a base widget, switches it to the text box vtable and initializes it; returns the
   box. */
s64 func_L00_00715710(char *box, s32 desc) {
    func_L00_00710750(box);
    *(s32 *)(box + 88) = (s32)mp_text_box_vtable;
    func_L00_00715788(box, desc);
    return (s32)box;
}
