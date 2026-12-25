/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

#include "network_allocator.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/net.h"

typedef struct {
    NetworkStringPair entries[128];
    s32 count;
} TextPairList;

extern char D_0019C5D8[];

/* Allocate and copy the two texts for the next pair. */
void func_01EF235C(TextPairList *list, char *first, char *second, s32 allocator)
{
    s32 arena;
    s32 firstSize = func_01EEDFE0(first);
    s32 secondSize = func_01EEDFE0(second);
    char *copy;
    s32 i;

    if (allocator != 0)
        arena = allocator;
    else
        arena = web_get_heap();

    if (list->entries[list->count].first != NULL)
        assert_fail(D_0019C5D8, 0x70);
    if (list->entries[list->count].second != NULL)
        assert_fail(D_0019C5D8, 0x71);

    list->entries[list->count].first = func_01EF04A4(arena, firstSize, 0, 0x74, D_0019C5D8);
    copy = func_01EF04A4(arena, secondSize, 0, 0x75, D_0019C5D8);
    i = list->count;
    list->entries[i].second = copy;
    web_copy_string(list->entries[i].first, first, firstSize);
    web_copy_string(list->entries[list->count].second, second, secondSize);
    list->count++;
}
