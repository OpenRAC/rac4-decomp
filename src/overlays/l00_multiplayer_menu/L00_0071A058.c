#include "common.h"
#include "menu_network_session.h"

extern void func_01EEF414(u8 *, s32);

void func_L00_0071A058(void)
{
    u8 *channel = D_0021DF68;
    if (channel != NULL)
        func_01EEF414(channel, 3);
}
