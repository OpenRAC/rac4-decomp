/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Returns 0 if the id is one of the first count entries of the array, else 1. */
s32 crypto_id_not_listed(s32 id, s32 count, s32 *list) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (id == *list++) {
            return 0;
        }
    }
    return 1;
}
