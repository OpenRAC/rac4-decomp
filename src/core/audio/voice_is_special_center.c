/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Returns 1 if value is among the count entries of a, else 0. */
s32 voice_is_special_center(s32 *list, s32 count, s32 value) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        if (list[i] == value) {
            found = 1;
            break;
        }
    }
    return found;
}
