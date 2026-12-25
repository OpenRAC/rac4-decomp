/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Returns 0 when the value appears among the first count entries of the list and 1 when it does not. */
s32 dnas_offset_not_listed_mp_2(s32 value, s32 count, s32 *list) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (value == *list++) {
            return 0;
        }
    }
    return 1;
}
