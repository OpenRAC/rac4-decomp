/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004CC228 (L39); names from relocations vs retail. */
#include "common.h"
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

extern void *crypto_malloc(s32);
extern void crypto_free(void *);

/* Allocates an empty pointer stack with room for 40 entries and the given compare function.
   Returns 0 if memory runs out. */
PointerStack *sk_new(s32 compare) {
    PointerStack *stack;
    s32 i;

    stack = crypto_malloc(sizeof(PointerStack));
    if (stack == 0) {
        return 0;
    }
    stack->items = crypto_malloc(0x28 * 4);
    if (stack->items != 0) {
        for (i = 0; i < 0x28; i++) {
            stack->items[i] = 0;
        }
        stack->compare = compare;
        stack->capacity = 0x28;
        stack->count = 0;
        stack->sorted = 0;
        return stack;
    }
    crypto_free(stack);
    return 0;
}
