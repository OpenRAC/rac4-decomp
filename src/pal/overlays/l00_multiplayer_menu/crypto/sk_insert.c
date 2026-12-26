/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 count;
    void **items;
    s32 f8;
    s32 capacity;
} PointerStack;

extern void *crypto_realloc(void *buffer, u32 newSize, u32 oldSize);

/* Inserts a word into a growable word list at an index (appends when the index is out of range). */
s32 sk_insert(PointerStack *list, void *value, s32 index) {
    s32 i;

    if (list->count + 1 >= list->capacity) {
        void **buf = crypto_realloc(list->items, list->capacity * 8, list->capacity * 4);
        if (buf == 0) {
            return 0;
        }
        list->items = buf;
        list->capacity = list->capacity * 2;
    }
    if (index >= list->count || index < 0) {
        list->items[list->count] = value;
    } else {
        void **data = list->items;
        void **prev = data - 1;
        for (i = list->count; i > index; i--) {
            data[i] = prev[i];
        }
        list->items[index] = value;
    }
    list->f8 = 0;
    list->count++;
    return list->count;
}
