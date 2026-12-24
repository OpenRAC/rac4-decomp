/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "pal/net_text_layout.h"

extern s32 func_0011AB04(const u8 *);
extern void func_01EEDDB0(u8 *, const u8 *, s32);
extern s32 func_01EFA604(NetTextContext *, u8 *, s32 *);
extern void func_01EF9D10(NetTextContext *);

/* Replaces the edited text, cut to the buffer's size, and lays the line out again. */
void func_01EFA2C8(NetTextContext *context, const u8 *text) {
    s32 *cursor = &context->fCC;
    s32 length;
    s32 size;

    func_01EF9D10(context);
    length = func_0011AB04(text);
    size = context->fB8;
    if (length >= size) {
        length = size;
    } else if (length < size - 1) {
        length++;
    }
    func_01EEDDB0(context->fB4, text, length + 1);
    func_01EFA604(context, context->fB4, cursor);
    context->fD4 = *cursor;
    context->fF4 = context->fF8;
    func_01EFAA2C(context, (s32)context->f80->f0);
}
