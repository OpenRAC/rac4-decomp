/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);

/* Gives a block back with `crypto_free`, unless the pointer is null. */
void crypto_free_if_set(void *block) {
    if (block != 0) {
        crypto_free(block);
    }
}
