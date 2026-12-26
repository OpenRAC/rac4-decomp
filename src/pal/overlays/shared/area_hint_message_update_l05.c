#include "pal/l05_00363038.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 cuboid_contains_point(void *, s32, s32);
extern void message_request_if_not_shown(s32, s32, s32);
extern s32 play_time_frames;
extern u8 player_action_records[];

// Walks the entries of `hero_list`; for each live one that `cuboid_contains_point` accepts, calls `message_request_if_not_shown` when the time window at `player_action_records` is clear.
void area_hint_message_update_l05(void *moby) {
    s32 *link = *(s32 **)((u8 *)moby + 0xAC);

    if (link != NULL && *link != -1) {
        s32 i;
        u8 **slot = hero_list;
        u8 *player = *slot;
        for (i = 0; i < 10; i++) {
            if (player != NULL && cuboid_contains_point(player + 0xA0, *link, 0) != 0) {
                u8 *w = player_action_records;
                if (*(u16 *)(w + 0x24) == 0 || (u32)(play_time_frames - *(s32 *)(w + 0x28)) > 180000U) {
                    message_request_if_not_shown(0x2F9C, 0x672, 2);
                }
            }
            slot++;
            player = *slot;
        }
    }
}
