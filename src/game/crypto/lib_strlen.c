/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 lib_strlen_bytes(s32, s32, s32, s32, s32, s32, s32, s32);

/* Returns the length of a string, through `lib_strlen_bytes`. */
s32 lib_strlen(s32 text, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return lib_strlen_bytes(text, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
