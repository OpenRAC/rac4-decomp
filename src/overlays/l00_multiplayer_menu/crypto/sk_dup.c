/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC190 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct PointerStackUnused {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 cmp;
} PointerStackUnused;

typedef struct PointerStack {
    s32 count;
    s32 *items;
    s32 sorted;
    s32 capacity;
    s32 compare;
} PointerStack;

extern PointerStack *sk_new(s32);
extern void *func_L00_004FAD00(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Returns a copy of a pointer stack with the same entries, capacity, sorted flag and compare
   function, or 0 if memory runs out. */
PointerStack *sk_dup(PointerStack *stack) {
    PointerStack *copy;
    s32 *items;

    copy = sk_new(stack->compare);
    if (copy != 0) {
        items = func_L00_004FAD00(copy->items, stack->capacity * 4, 0);
        if (items != 0) {
            copy->items = items;
            copy->count = stack->count;
            libc_memcpy(items, stack->items, stack->count * 4);
            copy->sorted = stack->sorted;
            copy->capacity = stack->capacity;
            copy->compare = stack->compare;
            return copy;
        }
    }
    return 0;
}
