/* cflags: -O1 */
#include "common.h"
#include "names/level_01.h"

extern s32 multiplayer_match_mode[];
extern s32 coop_campaign_active;

/* State 0x1F7 can bypass the usual threshold check. */
s32 func_L01_00498550(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);

    if (multiplayer_match_mode[0] == 0 && coop_campaign_active == 1 && *(s32 *)(data + 0x58) == 0x1F7)
        return 1;
    return *(s32 *)(data + 0x54) <= *(s32 *)(data + 4);
}
