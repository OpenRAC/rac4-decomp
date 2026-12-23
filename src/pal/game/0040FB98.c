/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Item;

extern s32 func_0040FC30(void *, s32, Item *, Item *, s32, s32, s32);

s32 func_0040FB98__pal(void *object, Item *a, Item *b, Item *c, Item *d, s32 arg5, s32 arg6, s32 arg7)
{
    Item first[2];
    Item second[2];

    first[0] = *a;
    first[1] = *b;
    second[0] = *c;
    second[1] = *d;
    return func_0040FC30(object, 2, first, second, arg5, arg6, arg7);
}
