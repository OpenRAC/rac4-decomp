/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

#include "network_allocator.h"
#include "network_diagnostic.h"
#include "network_string.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    NetworkStringPair entries[128];
    s32 count;
} TextPairList;

extern char str_cquery_params_cpp[];

/* Allocate and copy the two texts for the next pair. */
void string_pair_list_add(TextPairList *list, char *first, char *second, s32 allocator)
{
    s32 arena;
    s32 firstSize = web_string_size_with_terminator(first);
    s32 secondSize = web_string_size_with_terminator(second);
    char *copy;
    s32 i;

    if (allocator != 0)
        arena = allocator;
    else
        arena = web_get_heap();

    if (list->entries[list->count].first != NULL)
        assert_fail(str_cquery_params_cpp, 0x70);
    if (list->entries[list->count].second != NULL)
        assert_fail(str_cquery_params_cpp, 0x71);

    list->entries[list->count].first = heap_alloc(arena, firstSize, 0, 0x74, str_cquery_params_cpp);
    copy = heap_alloc(arena, secondSize, 0, 0x75, str_cquery_params_cpp);
    i = list->count;
    list->entries[i].second = copy;
    web_copy_string(list->entries[i].first, first, firstSize);
    web_copy_string(list->entries[list->count].second, second, secondSize);
    list->count++;
}
