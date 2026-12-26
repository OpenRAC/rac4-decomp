#include "common.h"
#include "names/game.h"

// Stores a byte into the object's sub-struct at 0x50 and sets the flag byte at 0x44 to 1.
void ui_text_widget_set_font(u8 *a0, s8 a1) {
    *(s8 *)(*(u8 **)(a0 + 0x40) + 0x50) = a1;
    *(s8 *)(a0 + 0x44) = 1;
}
