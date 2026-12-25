/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004CC538 (src/levels/39_multiplayer_menu/L39_004CC440.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

extern void sk_free(void *);

typedef struct { void *f0; void *items; } StackStorage;
extern void crypto_free(void *);

/* Frees a pointer stack's item array and the stack itself; a null stack is ignored. */
void sk_free(void *stack) {
    StackStorage *header = stack;
    if (header != 0) {
        if (header->items != 0) {
            crypto_free(header->items);
        }
        crypto_free(header);
    }
}
