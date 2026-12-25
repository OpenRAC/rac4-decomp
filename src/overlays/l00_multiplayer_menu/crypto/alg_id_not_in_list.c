/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Returns 1 if the value is not among the count entries of the array, else 0. */
s32 alg_id_not_in_list(s32 value, s32 count, s32 *list) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (value == *list++) {
            return 0;
        }
    }
    return 1;
}
