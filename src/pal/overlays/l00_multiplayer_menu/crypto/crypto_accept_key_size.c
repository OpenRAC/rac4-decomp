/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Accepts attribute 1 without storing anything and returns 0; other attributes return 0x2722. */
s32 crypto_accept_key_size(void *context, s32 mode)
{
    return mode == 1 ? 0 : 0x2722;
}

s32 func_L00_00518E30(void)
{
    return 0;
}

s32 func_L00_00518E38(void)
{
    return 0;
}

s32 func_L00_00518E40(void)
{
    return 0x2722;
}

s32 func_L00_00518E48(void)
{
    return 0x2722;
}

s32 func_L00_00518E50(void)
{
    return 0;
}

s32 func_L00_00518E58(void)
{
    return 0;
}

s32 func_L00_00518ED8(void)
{
    return 0;
}

s32 func_L00_00518EE0(void)
{
    return 0;
}
