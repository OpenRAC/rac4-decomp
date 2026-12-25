#include "common.h"
#include "names/game.h"

/* Sets (enable non-zero) or clears the given bits of the text widget's settings flags and marks
   the widget changed. */
// Set or clear bits in a 16-bit flag register.
void ui_text_widget_set_flags(void *widget, s32 mask, s32 enable) {
    void *temp_a0;
    void *temp_v1;
    u16 temp_v0;

    if (enable != 0) {
        temp_v1 = *(void **)(widget + 0x40);
        temp_v0 = *(u16 *)(temp_v1 + 0x40) | (u16)mask;
        *(u16 *)(temp_v1 + 0x40) = temp_v0;
    } else {
        temp_a0 = *(void **)(widget + 0x40);
        temp_v0 = *(u16 *)(temp_a0 + 0x40) & ~(u16)mask;
        *(u16 *)(temp_a0 + 0x40) = temp_v0;
    }
    *(u8 *)(widget + 0x44) = 1;
}
