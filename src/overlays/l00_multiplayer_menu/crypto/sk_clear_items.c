/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CC480). */
typedef struct { s32 count; void **items; } PointerStack;
/* Calls the release function on every non-null entry of a pointer stack, then empties it. */
void sk_clear_items(PointerStack *stack, void (*release)(void *)) {
    s32 i;
    if (stack != 0) {
        for (i = 0; i < stack->count; i++) {
            if (stack->items[i] != 0) {
                release(stack->items[i]);
            }
        }
        sk_zero((void *)stack);
    }
}
