/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    void **entries;
    s32 f8;
    s32 capacity;
    s32 f10;
} EntryList;

extern void *func_L00_004FB1D8(s32 size);
extern void crypto_free(void *memory);

/* Allocate an empty list with room for 40 entries. */
EntryList *func_L00_00508528__pal(s32 arg0) {
    EntryList *list = func_L00_004FB1D8(sizeof(EntryList));
    s32 i;

    if (list == NULL) {
        return NULL;
    }
    list->entries = func_L00_004FB1D8(40 * sizeof(void *));
    if (list->entries != NULL) {
        for (i = 0; i < 40; i++) {
            list->entries[i] = NULL;
        }
        list->f10 = arg0;
        list->capacity = 40;
        list->count = 0;
        list->f8 = 0;
        return list;
    }
    crypto_free(list);
    return NULL;
}
