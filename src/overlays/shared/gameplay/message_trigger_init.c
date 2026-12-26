/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void message_trigger_reset_used(void *);
extern u32 u32_high_half(u32 arg0);
extern s32 multiplayer_match_mode[];
extern s32 coop_campaign_active[];

/* Initializes a message trigger: removes it if it does not apply to the current game mode, else
   copies the high halfwords of the four message words to the id array and resets the used flags. */
void message_trigger_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u32 *src;
    s16 *dst;
    s32 n;

    if ((multiplayer_match_mode[0] == 0 && coop_campaign_active[0] == 1 && pvars[0x90] == coop_campaign_active[0])
        || (!(multiplayer_match_mode[0] == 0 && coop_campaign_active[0] == 1) && pvars[0x90] == 2)) {
        func_L00_005DD4A0(moby);
        return;
    }
    moby[0x30] = 0xFF;
    dst = (s16 *)(pvars + 0x84);
    src = (u32 *)(pvars + 0x50);
    n = 3;
    do {
        n -= 1;
        *dst = u32_high_half(*src);
        src++;
        dst++;
    } while (n >= 0);
    message_trigger_reset_used(moby);
    pvars[0x96] = 0;
}
