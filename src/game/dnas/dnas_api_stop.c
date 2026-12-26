/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_service_stop(s32, s32, s32, s32, s32, s32, s32, s32);

/* Passes its eight arguments to `dnas_service_stop` and returns the result. */
s32 dnas_api_stop(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_service_stop(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
