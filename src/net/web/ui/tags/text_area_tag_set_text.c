/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "pal/net_text_layout.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(const u8 *);
extern void web_strncpy(u8 *, const u8 *, s32);
extern s32 text_area_tag_wrap_lines(NetTextContext *, u8 *, s32 *);
extern void text_area_tag_clear_text(NetTextContext *);

/* Replaces the edited text, cut to the buffer's size, and lays the line out again. */
void text_area_tag_set_text(NetTextContext *context, const u8 *text) {
    s32 *cursor = &context->fCC;
    s32 length;
    s32 size;

    text_area_tag_clear_text(context);
    length = libc_strlen(text);
    size = context->fB8;
    if (length >= size) {
        length = size;
    } else if (length < size - 1) {
        length++;
    }
    web_strncpy(context->fB4, text, length + 1);
    text_area_tag_wrap_lines(context, context->fB4, cursor);
    context->fD4 = *cursor;
    context->fF4 = context->fF8;
    text_area_tag_update_cursor(context, (s32)context->f80->f0);
}
