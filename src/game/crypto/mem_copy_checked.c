/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern void lib_memcpy(s32, s32, s32, s32, s32, s32, s32, s32);

/* Calls `lib_memcpy` with the same arguments unless the length (the third) is 0; copies memory. */
void mem_copy_checked(s32 destination, s32 arg1, s32 length, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    if (length) {
        lib_memcpy(destination, arg1, length, arg3, arg4, arg5, arg6, arg7);
    }
}
