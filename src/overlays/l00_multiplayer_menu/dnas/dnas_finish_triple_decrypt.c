/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_finish_decrypt_menu(s32, s32, s32, s32, s32, s32, s32, s32);

/* Forwards its arguments to the decryption finish routine and returns its status. */
s32 dnas_finish_triple_decrypt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_finish_decrypt_menu(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}
