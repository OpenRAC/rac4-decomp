/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 (*crypto_free_func[])(void *);

/* Call the function that `crypto_free_func` holds and return its result. */
s32 crypto_free(void *memory) {
    return crypto_free_func[0](memory);
}
