/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004D1C00. */
extern s32 dnas_finish_decrypt_mp(Request *);

s32 dnas_finish_decrypt_forward_mp(Request *request)
{
    return dnas_finish_decrypt_mp(request);
}
