/* cflags: -O1 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 multiplayer_match_mode[];
extern s32 coop_campaign_active;

/* State 0x1F7 can bypass the usual threshold check. */
s32 objective_check_count_goal(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);

    if (multiplayer_match_mode[0] == 0 && coop_campaign_active == 1 && *(s32 *)(data + 0x58) == 0x1F7)
        return 1;
    return *(s32 *)(data + 0x54) <= *(s32 *)(data + 4);
}
