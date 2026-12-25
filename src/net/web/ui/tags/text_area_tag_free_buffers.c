/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x8];
    s32 f8;
};
struct Type1 {
    char _p0[0x80];
    Type2 *f80;
    char _p84[0x30];
    s32 fB4;
    char _pB8[0x60];
    s32 f118;
};

s32 func_01EF0550(s32, s32);

/* Frees the two buffers of a text area tag, at +0xB4 and +0x118, and clears the pointers. */
void text_area_tag_free_buffers(Type1 *tag) {
    s32 lines;
    s32 text;

    text = tag->fB4;
    if (text != 0) {
        func_01EF0550(tag->f80->f8, text);
        tag->fB4 = 0;
    }
    lines = tag->f118;
    if (lines != 0) {
        func_01EF0550(tag->f80->f8, lines);
        tag->f118 = 0;
    }
}
