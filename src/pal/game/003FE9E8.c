/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Entry {
    s32 f00;
    s32 f04;
    s32 f08;
} Entry;

typedef struct EntryList {
    u32 count;
    u32 capacity;
    Entry *entries;
} EntryList;

extern void *func_004033B0(u32 length);
extern void func_00403330(void *, const void *, u32);
extern void func_00403440(void *buffer);

// Appends {a, b, c} to the list, growing it by 10 entries when full; returns 0x206 if the allocation fails, else 0.
s32 func_003FE9E8__pal(EntryList *list, s32 a, s32 b, s32 c)
{
    if (list->capacity < list->count + 1) {
        u32 capacity = list->count + 10;
        Entry *entries = func_004033B0(capacity * sizeof(Entry));

        if (entries == NULL) {
            return 0x206;
        }
        func_00403330(entries, list->entries, list->count * sizeof(Entry));
        func_00403440(list->entries);
        list->entries = entries;
        list->capacity = capacity;
    }
    list->entries[list->count].f00 = a;
    list->entries[list->count].f04 = b;
    list->entries[list->count++].f08 = c;
    return 0;
}
