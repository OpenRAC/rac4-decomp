/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);

/* Gives a block back with `crypto_free`, unless the pointer is null. */
void func_L00_0051A9F0(void *block) {
    if (block != 0) {
        crypto_free(block);
    }
}
