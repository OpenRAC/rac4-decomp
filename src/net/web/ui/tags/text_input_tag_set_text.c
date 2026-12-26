/* cflags: @ee296 @eeas -O2 -G0 -mno-split-addresses -fno-gcse */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct TextInputTagVtable {
    u8 pad0[0x7C];
    f32 (*measure_range)(void *, s32, s32);
} TextInputTagVtable;

typedef struct TextInputTag {
    u8 pad0[0xB0];
    TextInputTagVtable *vtable;
    u8 pad1[0xB8 - 0xB4];
    char text[0x2C0 - 0xB8];
    s32 cursor_position;
    u8 pad2[0x2DC - 0x2C4];
    s32 window_start;
    s32 window_end;
    u8 pad3[0x4E4 - 0x2E4];
    f32 max_width;
} TextInputTag;

extern char *libc_strncpy(char *, char *, s32);
extern void text_input_tag_clear_text(u8 *p);

/* Resets the text input, copies the text in, and moves the start of the visible window back from
   the end while the text still fits the box. */
void text_input_tag_set_text(TextInputTag *tag, char *text, s32 length) {
    f32 width;
    void *fn;
    void *fn2;

    text_input_tag_clear_text((u8 *)tag);
    libc_strncpy(tag->text, text, 0x200);
    tag->cursor_position = length;
    tag->window_end = length;
    fn = tag->vtable;
    fn = ((TextInputTagVtable *)fn)->measure_range;
    width = ((f32 (*)(void *, s32, s32))fn)(tag, 0, length);
    if (tag->cursor_position > 0 && tag->max_width < width) {
        tag->window_start = tag->cursor_position;
        do {
            tag->window_start--;
            fn2 = tag->vtable;
            fn2 = ((TextInputTagVtable *)fn2)->measure_range;
            width = ((f32 (*)(void *, s32, s32))fn2)(tag, tag->window_start, tag->cursor_position);
        } while (width < tag->max_width);
    }
}
