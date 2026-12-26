/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
typedef struct { char *first, *second; } TextPair;
typedef struct { TextPair entries[128]; s32 count; } TextPairList;
extern s32 string_pair_list_count(void *);
extern void string_pair_list_add(TextPairList *, char *, char *, s32);
/* Appends copies of every pair in the source list to the destination list. */
void string_pair_list_append(TextPairList *dest, TextPairList *source, s32 allocator)
{
    s32 i = 0;
    s32 count = string_pair_list_count(source);
    for (; i < count; i++) {
        string_pair_list_add(dest, source->entries[i].first, source->entries[i].second, allocator);
    }
}
