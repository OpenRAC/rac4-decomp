/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_003F19A0(s32, u8 *, u32, u8 *);

/* Forwards the request, passing the data pointer twice. */
s32 func_003F1978(s32 size, u32 len, u8 *data)
{
    return func_003F19A0(size, data, len, data);
}
