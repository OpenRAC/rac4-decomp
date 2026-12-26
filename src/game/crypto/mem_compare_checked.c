/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 lib_memcmp(s32, s32, s32);
/* Returns 0 for a length of 0, otherwise the result of `lib_memcmp` (a memory compare) on a, second
   and length. */
s32 mem_compare_checked(s32 first, s32 second, s32 length) {
    if (length == 0) {
        return 0;
    }
    return lib_memcmp(first, second, length);
}
