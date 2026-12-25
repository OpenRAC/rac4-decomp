#include "common.h"
#include "names/levels.h"

// `sk_delete` on the last index (+0x0 - 1), or 0 when empty.

typedef struct PointerStack {
    s32 count;
} PointerStack;

extern s32 sk_delete(PointerStack *arg0, s32 arg1);

/* Removes and returns the last entry of a pointer stack, or returns 0 when it is null or empty. */
s32 sk_pop(PointerStack *stack) {
    if (stack == 0 || stack->count <= 0) {
        return 0;
    }
    return sk_delete(stack, stack->count - 1);
}
