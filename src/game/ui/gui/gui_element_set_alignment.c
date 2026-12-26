/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct GuiElement GuiElement;
struct GuiElement {
    char _p0[0xC];
    s32 flags;
};

/* Sets the two 2-bit alignment fields of an element: horizontal in bits 9-10 and vertical in
   bits 11-12. */
void gui_element_set_alignment(GuiElement *element, s32 horizontal, s32 vertical) {
    element->flags = (s32) ((((element->flags & 0xFFFFF9FF) | (horizontal << 9)) & 0xFFFFE7FF) | (vertical << 0xB));
}
