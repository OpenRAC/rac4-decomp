/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"

s32 func_01EC5150(s32);

s32 func_01EC5280(s32 index)
{
    s32 x = func_01EC5248((u32)index);

    if (func_01EC5150(x) == 0) {
        return 0;
    }
    return x;
}
