/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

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

extern void *func_004033B0(u32);
extern void func_00403308(void *, s32, u32);
extern void func_00403330(void *, const void *, u32);
extern void func_00403440(void *);

s32 func_0040A810__pal(MenuRecordList *list, s32 tag, void *descriptor, s32 length, void *payload)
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
        entries = func_004033B0(bytes);
        if (entries == NULL) {
            return 0x803;
        }
        func_00403308(entries, 0, bytes);
        func_00403330(entries, list->entries, list->capacity * sizeof(*entries));
        func_00403440(list->entries);
        list->entries = entries;
        while (list->capacity < capacity) {
            entry = func_004033B0(sizeof(*entry));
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
