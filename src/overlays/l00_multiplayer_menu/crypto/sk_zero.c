/* cflags: @ee29 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
s32 libc_memset();
/* Zeroes a pointer stack's entries and sets its count to 0. */
void sk_zero(void *stack) {
    s32 count;

    if (stack != NULL) {
        count = (*(s32 *)((u8 *)(stack) + 0));
        if (count > 0) {
            libc_memset((*(s32 *)((u8 *)(stack) + 4)), 0, count * 4);
            (*(s32 *)((u8 *)(stack) + 0)) = 0;
        }
    }
}
