#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_005BC980(void *p);
extern s32 func_L00_005C9710(s32);
extern s32 moby_activate_if_idle(void *object);
extern void message_pick_and_request(void *object);
extern void station_queue_timed_hints(void *object);
extern void message_cancel(s16 a, s32 b);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern s16 message_candidates[];
extern s32 current_zone_index_short[];

/* Updates one object: on state 1 it sets the flag at +0xBE and runs its helpers, then clears the entries at `message_candidates` when the counter is high enough. */
void timed_hint_message_update(u8 *object)
{
    s32 *slot;
    s32 set;
    u8 flags;
    s32 count;
    s32 big;
    u8 *entry;
    u8 *end;

    slot = *(s32 **)(object + 0xAC);
    if (moby_activate_if_idle(object) == 0) {
        if (object[0x20] == 1) {
            flags = object[0xBE];
            if (((flags ^ 1) & 1) != 0) {
                set = 1;
                object[0xBE] = (u8)(flags | 1);
            } else {
                set = 0;
            }
            if (set != 0) {
                *slot = 0xA8C;
                if (multiplayer_match_mode == 0 && coop_campaign_active == 0) {
                    station_queue_timed_hints(object);
                }
            }
            if (func_L00_005BC980(slot) != 0) {
                message_pick_and_request(object);
                moby_set_state_level(object, 2, -1);
                count = current_mission;
            } else {
                count = current_mission;
            }
        } else {
            count = current_mission;
        }
        big = count >= 8;
        if (big || current_zone_index_short[0] != 0) {
            entry = (u8 *)message_candidates;
            end = entry + 0x78;
            do {
                if (func_L00_005C9710(*(s16 *)entry) != 0) {
                    message_cancel(*(s16 *)entry, 0);
                }
                entry += 0x14;
            } while ((s32)entry < (s32)end);
        }
    }
}
