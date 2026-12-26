#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern s32 libc_strcpy(void *, void *);
extern s32 libc_strlen(u8 *);
extern void mp_text_box_wrap_lines(void *);

// Appends the string arg1 to the buffer at +0xB7C if it fits below 0x400 bytes, then updates the object.
void mp_text_box_append_text(u8 *arg0, u8 *arg1) {
    s32 len = libc_strlen(arg1);
    s32 pos = *(s32 *)(arg0 + 0xF7C);

    if (len + pos < 0x400) {
        *(s32 *)(arg0 + 0xB78) = 0;
        libc_strcpy(arg0 + (pos + 0xB7C), arg1);
        *(s32 *)(arg0 + 0xF7C) = *(s32 *)(arg0 + 0xF7C) + len;
        mp_text_box_wrap_lines(arg0);
    }
}
