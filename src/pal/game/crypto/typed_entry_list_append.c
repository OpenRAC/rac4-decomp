/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050CC90. */
typedef struct {
    s32 length;
    void *payload;
    s32 tag;
    void *descriptor;
} MenuRecordEntry;

typedef struct {
    u32 flags;
    u32 count;
    u32 capacity;
    MenuRecordEntry **entries;
} MenuRecordList;

extern void *lib_malloc(u32);
extern void mem_set_checked(void *, s32, u32);
extern void mem_copy_checked(void *, const void *, u32);
extern void lib_free(void *);

/* Appends a tagged item (tag, descriptor, length, payload) to a list, growing it by 10 entries
   when full. Returns 0x804 for tag 0x1F without a descriptor and 0x803 when memory runs out. */
s32 typed_entry_list_append(MenuRecordList *list, s32 tag, void *descriptor, s32 length, void *payload)
{
    u32 capacity;
    u32 bytes;
    MenuRecordEntry **entries, *entry;

    if (tag == 0x1F && descriptor == NULL) {
        return 0x804;
    }
    if (list->count >= list->capacity) {
        capacity = list->capacity + 10;
        bytes = capacity * sizeof(*entries);
        if (bytes < list->capacity * sizeof(*entries)) {
            return 0x803;
        }
        entries = lib_malloc(bytes);
        if (entries == NULL) {
            return 0x803;
        }
        mem_set_checked(entries, 0, bytes);
        mem_copy_checked(entries, list->entries, list->capacity * sizeof(*entries));
        lib_free(list->entries);
        list->entries = entries;
        while (list->capacity < capacity) {
            entry = lib_malloc(sizeof(*entry));
            list->entries[list->capacity] = entry;
            if (entry == NULL) {
                return 0x803;
            }
            list->capacity++;
        }
    }
    list->entries[list->count]->length = length;
    list->entries[list->count]->payload = payload;
    list->entries[list->count]->tag = tag;
    list->entries[list->count]->descriptor = descriptor;
    list->count++;
    return 0;
}
