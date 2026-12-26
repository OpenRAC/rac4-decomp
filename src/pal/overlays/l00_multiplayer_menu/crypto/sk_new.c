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

extern void *crypto_malloc(s32 size);
extern void crypto_free(void *memory);

/* Allocate an empty list with room for 40 entries. */
EntryList *sk_new(s32 arg0) {
    EntryList *list = crypto_malloc(sizeof(EntryList));
    s32 i;

    if (list == NULL) {
        return NULL;
    }
    list->entries = crypto_malloc(40 * sizeof(void *));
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
