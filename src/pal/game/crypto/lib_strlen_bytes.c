/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Count the bytes before the string terminator. */
s32 lib_strlen_bytes(s32 address, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 start = address;

    while (*(const s8 *)address) {
        address++;
    }
    return address - start;
}
