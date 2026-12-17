#include "common.h"

s32 func_L11_00493E18(u8 *object)
{
    u8 *parent;
    if (*(s16 *)(object + 0xBC) == 0x2052)
        return 1;
    parent = *(u8 **)(object + 0xB8);
    if (parent && *(s16 *)(parent + 0xBC) == 0x2038)
        return 1;
    return 0;
}
