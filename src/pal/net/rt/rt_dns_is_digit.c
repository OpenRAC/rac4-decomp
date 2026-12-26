#include "common.h"
#include "names/pal/net.h"
s32 rt_dns_is_digit(s32 character)
{
    s32 below = character < 48;
    if (character < 58) {
        if (!below)
            return 1;
    }
    return 0;
}
