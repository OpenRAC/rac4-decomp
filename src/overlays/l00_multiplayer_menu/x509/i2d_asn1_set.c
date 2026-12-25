/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 *items;
} Stack;

extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);

/* Encodes a stack as a DER SET or SEQUENCE with the given tag and class, using `i2d` for each
   element. Returns the total length, 0 for a null stack. */
s32 i2d_ASN1_SET(Stack *stack, s32 *pp, s32 (*i2d)(s32, void *), s32 tag, s32 tag_class) {
    s32 cursor[4];
    s32 content_length;
    s32 i;
    s32 total_length;

    content_length = 0;
    if (stack == NULL) {
        return 0;
    }
    for (i = stack->count - 1; i >= 0; i--) {
        content_length += i2d(stack->items[i], NULL);
    }
    total_length = ASN1_object_size(1, content_length, tag);
    if (pp == NULL) {
        return total_length;
    }
    cursor[0] = *pp;
    ASN1_put_object(cursor, 1, content_length, tag, tag_class);
    for (i = 0; i < stack->count; i++) {
        i2d(stack->items[i], cursor);
    }
    *pp = cursor[0];
    return total_length;
}
