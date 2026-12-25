/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} S;

extern void *func_004FAD00();
extern void *crypto_malloc();

/* Grows the list's pointer array to hold at least n entries. Returns 0, or 1 on allocation
   failure. */
s32 crypto_attrs_reserve(S *attrs, s32 capacity) {
    s32 old_capacity;
    void *items;
    if (attrs->unk8 >= capacity) {
        return 0;
    }
    if (capacity <= 0) {
        return 0;
    }
    old_capacity = attrs->unk8;
    if (attrs->unkC == 0) {
        items = crypto_malloc(capacity * 4);
    } else {
        items = func_004FAD00((void *)attrs->unkC, capacity * 4, old_capacity * 4);
    }
    if (items == 0) {
        return 1;
    }
    attrs->unkC = (s32)items;
    attrs->unk8 = capacity;
    return 0;
}
