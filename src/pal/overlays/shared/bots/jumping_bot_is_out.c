/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"

extern s64 jumping_bot_is_down(void *object);

/* Returns 1 when the moby is in mode 8, state 27 and the byte at vars+0x458 is clear. */
u32 jumping_bot_is_out(void *moby)
{
    u32 vars;
    u32 result;
    u8 flag;

    vars = (u32)*(u8 **)((u8 *)moby + 0xAC);
    flag = ((u8 *)vars)[0x458];
    result = 0;
    if (flag == 0) {
        vars = jumping_bot_is_down(moby) != 0;
        result = vars;
    }
    vars = result;
    return vars;
}
