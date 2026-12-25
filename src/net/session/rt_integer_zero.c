/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns 1 when all 128 words of the big integer are zero. */
s32 rt_integer_zero(s32 *number) {
    s32 i;

    for (i = 0; i < 0x80; i++) {
        if (number[i] != 0) {
            return 0;
        }
    }
    return 1;
}
