/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 unk0;
    s32 count;
    s32 capacity;
    s32 entries;
} CryptoAttrList;

extern void *func_004FAD00();
extern void *crypto_malloc();

/* Grows the list's pointer array to hold at least n entries. Returns 0, or 1 on allocation
   failure. */
s32 crypto_attrs_reserve(CryptoAttrList *attrs, s32 capacity) {
    s32 old_capacity;
    void *items;
    if (attrs->capacity >= capacity) {
        return 0;
    }
    if (capacity <= 0) {
        return 0;
    }
    old_capacity = attrs->capacity;
    if (attrs->entries == 0) {
        items = crypto_malloc(capacity * 4);
    } else {
        items = func_004FAD00((void *)attrs->entries, capacity * 4, old_capacity * 4);
    }
    if (items == 0) {
        return 1;
    }
    attrs->entries = (s32)items;
    attrs->capacity = capacity;
    return 0;
}
