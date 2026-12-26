/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u8 pad[0x14];
    f32 (*measure_width)(void *, void *, void *, s32);
} RendererVtable;

extern s32 libc_strlen(void *);
extern s32 utf8_delete_prev_char(s32, s32);

/* Removes characters from the end of a string, in place, until its drawn width fits the limit.
   Returns the original byte length minus the number of characters removed. */
s32 utf8_truncate_to_width(s32 text, s32 font, RendererVtable **drawer, f32 max_width)
{
    s32 len = libc_strlen((void *)text);
    s32 prev = len;
    s32 removed = 0;

    if (max_width < (*drawer)->measure_width(drawer, (void *)font, (void *)text, len)) {
        do {
            prev = utf8_delete_prev_char(text, prev);
            removed++;
        } while (max_width < (*drawer)->measure_width(drawer, (void *)font, (void *)text, len));
    }
    return len - removed;
}
