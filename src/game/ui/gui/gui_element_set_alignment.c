/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC];
    s32 fC;
};

/* Sets the two 2-bit alignment fields of an element: horizontal in bits 9-10 and vertical in
   bits 11-12. */
void gui_element_set_alignment(Type1 *element, s32 horizontal, s32 vertical) {
    element->fC = (s32) ((((element->fC & 0xFFFFF9FF) | (horizontal << 9)) & 0xFFFFE7FF) | (vertical << 0xB));
}
