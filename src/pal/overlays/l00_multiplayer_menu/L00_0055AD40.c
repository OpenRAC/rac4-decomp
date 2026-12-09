/* cflags: @ee296 -O2 -G0 */
#include "pal/menu_transfer.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_004D1C00. */
extern s32 func_L00_0055A7F8(Request *);

s32 func_L00_0055AD40(Request *request)
{
    return func_L00_0055A7F8(request);
}
