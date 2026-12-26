#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *p);
extern s32 message_is_pending(s32);
extern s32 moby_activate_if_idle(void *object);
extern void message_pick_and_request(void *object);
extern void station_queue_timed_hints(void *object);
extern void message_cancel_pal(s16 a, s32 b);
extern void func_00474368(u8 *object, s32 new_state, s32 param);
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern s16 message_candidates[];
extern s32 current_zone_index[];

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
                *slot = 2250;
                if (D_0021E8A4 == 0 && coop_campaign_active == 0) {
                    station_queue_timed_hints(object);
                }
            }
            if (timer_tick_pal(slot) != 0) {
                message_pick_and_request(object);
                func_00474368(object, 2, -1);
                count = current_mission;
            } else {
                count = current_mission;
            }
        } else {
            count = current_mission;
        }
        big = count >= 8;
        if (big || current_zone_index[0] != 0) {
            entry = (u8 *)message_candidates;
            end = entry + 0x78;
            do {
                if (message_is_pending(*(s16 *)entry) != 0) {
                    message_cancel_pal(*(s16 *)entry, 0);
                }
                entry += 0x14;
            } while ((s32)entry < (s32)end);
        }
    }
}
