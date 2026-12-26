/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

typedef struct Entry {
    s32 block;
    s32 size;
    s32 release;
} Entry;

typedef struct EntryList {
    u32 count;
    u32 capacity;
    Entry *entries;
} EntryList;

extern void *lib_malloc(u32 length);
extern void mem_copy_checked(void *, const void *, u32);
extern void lib_free(void *buffer);

// Appends {a, b, c} to the list, growing it by 10 entries when full; returns 0x206 if the allocation fails, else 0.
s32 func_003FE9E8__pal(EntryList *list, s32 block, s32 size, s32 release)
{
    if (list->capacity < list->count + 1) {
        u32 capacity = list->count + 10;
        Entry *entries = lib_malloc(capacity * sizeof(Entry));

        if (entries == NULL) {
            return 0x206;
        }
        mem_copy_checked(entries, list->entries, list->count * sizeof(Entry));
        lib_free(list->entries);
        list->entries = entries;
        list->capacity = capacity;
    }
    list->entries[list->count].block = block;
    list->entries[list->count].size = size;
    list->entries[list->count++].release = release;
    return 0;
}
