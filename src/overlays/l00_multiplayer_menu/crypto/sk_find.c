/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004CC2C8 (src/levels/39_multiplayer_menu/L39_004CBF70.c, GPL-3.0), the same code in both games. */

typedef s32 (*Cmp_004CC2C8)(const void *, const void *);
typedef struct PointerStack {
    s32 count;
    s32 *items;
    s32 sorted;
    u8 padC[4];
    Cmp_004CC2C8 compare;
} PointerStack;
extern void libc_qsort(void *, s32, s32, Cmp_004CC2C8);
extern void *libc_bsearch(const void *, const void *, s32, s32, Cmp_004CC2C8);
/* Returns the index of an entry in a pointer stack, or -1. Without a compare function it matches
   the pointer itself; with one it sorts the stack and searches it, then backs up to the first
   equal entry. */
s32 sk_find(PointerStack *stack, s32 item) {
    s32 i;
    s32 *match;
    Cmp_004CC2C8 compare = stack->compare;
    if (compare == 0) {
        for (i = 0; i < stack->count; i++) {
            if (stack->items[i] == item) {
                return i;
            }
        }
        return -1;
    }
    if (stack->sorted == 0) {
        libc_qsort(stack->items, stack->count, 4, compare);
        stack->sorted = 1;
    }
    if (item == 0) {
        return -1;
    }
    match = libc_bsearch(&item, stack->items, stack->count, 4, compare);
    if (match == 0) {
        return -1;
    }
    for (i = match - stack->items; i > 0; i--) {
        if (stack->compare(&stack->items[i - 1], &item) < 0) {
            break;
        }
    }
    return i;
}
