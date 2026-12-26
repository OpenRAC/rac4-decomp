/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct TextAreaTag TextAreaTag;
typedef struct TagContext TagContext;
struct TagContext {
    char _p0[0x8];
    s32 heap;
};
struct TextAreaTag {
    char _p0[0x80];
    TagContext *context;
    char _p84[0x30];
    s32 text;
    char _pB8[0x60];
    s32 lines;
};

s32 heap_free(s32, s32);

/* Frees the two buffers of a text area tag, at +0xB4 and +0x118, and clears the pointers. */
void text_area_tag_free_buffers(TextAreaTag *tag) {
    s32 lines;
    s32 text;

    text = tag->text;
    if (text != 0) {
        heap_free(tag->context->heap, text);
        tag->text = 0;
    }
    lines = tag->lines;
    if (lines != 0) {
        heap_free(tag->context->heap, lines);
        tag->lines = 0;
    }
}
