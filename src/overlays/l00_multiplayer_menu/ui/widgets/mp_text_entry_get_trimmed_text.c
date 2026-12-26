#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s32 libc_strlen(u8 *);

// Trim trailing spaces of the string at +0x28C of the object (never below one
// character) and return it.
u8 *mp_text_entry_get_trimmed_text(u8 *object) {
    u8 *text = object + 0x28C;
    s32 length = libc_strlen(text) - 1;
    if (length > 0 && text[length] == 0x20) {
        do {
            length--;
        } while (length > 0 && text[length] == 0x20);
    }
    text[length + 1] = 0;
    return text;
}
