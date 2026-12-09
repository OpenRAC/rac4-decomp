/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 60 / disc 68. A callback references 0051D020, eight bytes after
 * the catalogue start. The comparator body matches at the referenced entry.
 * venv/Scripts/python.exe -B tools/check_func.py --version pal func_L00_0051D018 nonmatching/pal/l00_multiplayer_menu/func_L00_0051D018.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 length;
    const u8 *bytes;
} Buffer;

extern s32 func_0011A2DC(const void *, const void *, s32);

s32 func_L00_0051D018(const Buffer **left, const Buffer **right)
{
    const Buffer *a = *left;
    const Buffer *b = *right;
    s32 difference = a->length - b->length;

    if (difference == 0) {
        difference = func_0011A2DC(a->bytes, b->bytes, a->length);
    }
    return difference;
}
