/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/resident_data.h"

typedef struct { s32 f0; s32 f4; } Type1;
typedef s32 (*Type2)(u8 *, Type1);
typedef struct { char pad0[0x5C]; Type2 f60; } Type3;
extern s32 rt_socket_api[];
/* Forward the value to the installed network callback. */
s32 func_01EA8C08(u8 *out, Type1 value)
{
    return ((Type3 *)rt_socket_api[0])->f60(out, value);
}
