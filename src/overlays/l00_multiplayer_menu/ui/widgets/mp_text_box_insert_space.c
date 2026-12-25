#include "common.h"
#include "names/levels.h"

/* Shifts the bytes from start + offset one place up within the buffer, writes a space there and
   terminates it. */
void mp_text_box_insert_space(s32 unused0, u8 *text, s32 start, s32 size, s32 offset) {
    s32 i;

    (void)unused0;
    for (i = size - 2; i >= start + offset; i--) {
        text[i + 1] = text[i];
    }
    text[start + offset] = 0x20;
    text[size - 1] = 0;
}
