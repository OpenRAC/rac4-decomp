/* cflags: @ee296 -Os -G0 */
#include "common.h"
typedef struct { char *first, *second; } TextPair;
typedef struct { TextPair entries[128]; s32 count; } TextPairList;
extern s32 func_01EF2624(void *);
extern void func_01EF235C(TextPairList *, char *, char *, s32);
/* Appends copies of every pair in the source list to the destination list. */
void func_01EF2588__pal(TextPairList *dest, TextPairList *source, s32 allocator)
{
    s32 i = 0;
    s32 count = func_01EF2624(source);
    for (; i < count; i++) {
        func_01EF235C(dest, source->entries[i].first, source->entries[i].second, allocator);
    }
}
