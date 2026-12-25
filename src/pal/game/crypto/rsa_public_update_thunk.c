/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 rsa_public_update(s32, s32, s32, s32, s32, s32, s32, s32);

/* Forwards all arguments to the RSA public update. */
s32 rsa_public_update_thunk(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return rsa_public_update(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
