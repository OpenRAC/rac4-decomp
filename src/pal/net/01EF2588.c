/* cflags: @ee296 -Os -G0 */
#include "common.h"
typedef struct { char *first, *second; } TextPair;
typedef struct { TextPair entries[128]; s32 count; } TextPairList;
extern s32 func_01EF2624(void *);
extern void func_01EF235C(TextPairList *, char *, char *, s32);
void func_01EF2588__pal(TextPairList *dst, TextPairList *src, s32 allocator)
{
    s32 i = 0;
    s32 n = func_01EF2624(src);
    for (; i < n; i++) {
        func_01EF235C(dst, src->entries[i].first, src->entries[i].second, allocator);
    }
}
