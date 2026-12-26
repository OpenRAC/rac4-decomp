#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005E6058(void *, s32, s32);
extern void message_request_if_not_shown(s32, s32, s32);
extern s32 play_time_frames;
extern u8 player_action_records_short[];
extern u8 *hero_list_short[];

// Walks the entries of `hero_list_short`; for each live one that func_L00_005E6058 accepts, calls `message_request_if_not_shown` when the time window at `player_action_records_short` is clear.
void area_hint_message_update_l05(void *moby) {
    s32 *link = *(s32 **)((u8 *)moby + 0xAC);

    if (link != NULL && *link != -1) {
        s32 i;
        u8 **slot = hero_list_short;
        u8 *player = *slot;
        for (i = 0; i < 10; i++) {
            if (player != NULL && func_L00_005E6058(player + 0xA0, *link, 0) != 0) {
                u8 *w = player_action_records_short;
                if (*(u16 *)(w + 0x24) == 0 || (u32)(play_time_frames - *(s32 *)(w + 0x28)) > 0x34BC0U) {
                    message_request_if_not_shown(0x2F9C, 0x672, 2);
                }
            }
            slot++;
            player = *slot;
        }
    }
}
