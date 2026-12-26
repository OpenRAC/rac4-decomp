#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 libc_strlen(const char *text);

/* Trim trailing spaces from the text at +0x284, preserving a space after 0x80. */
char *mp_keyboard_get_trimmed_text(u8 *object) {
    u8 *text;
    s32 index;

    text = object + 0x284;
    index = libc_strlen((const char *)text) - 1;
    while (index > 0 && text[index] == ' ' && text[index - 1] != 0x80) {
        index -= 1;
    }
    text[index + 1] = 0;
    return (char *)text;
}
