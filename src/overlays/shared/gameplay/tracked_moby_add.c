#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 tracked_mobys[];
extern s32 tracked_moby_times[];
extern s32 game_frame_count;
s32 tracked_moby_last_id = 0;

extern void tracked_moby_notify_added(s32 object);
extern void tracked_moby_slot_set(s32 index, s32 value_a, s32 value_b);
extern void tracked_moby_slot_clear(s32 index);
extern s32 tracked_moby_slot_is_free(s32 index);

/* Stores the moby in the first free slot, or evicts the oldest one, under a new id and returns
   the id. */
s32 tracked_moby_add(s32 moby) {
    s32 *time;
    s32 new_id;
    s32 i;
    s32 oldest_time;
    s32 oldest_slot;

    new_id = tracked_moby_last_id + 1;
    i = 0;
    time = tracked_moby_times;
    oldest_slot = 0;
    oldest_time = game_frame_count;
    tracked_moby_last_id = new_id;
    for (; i < 0x19; i++, time++) {
        if (tracked_moby_slot_is_free(i) != 0) {
            tracked_moby_slot_clear(i);
            tracked_moby_slot_set(i, moby, new_id);
            return new_id;
        }
        if (*time < oldest_time) {
            oldest_time = *time;
            oldest_slot = i;
        }
    }
    tracked_moby_notify_added(tracked_mobys[oldest_slot]);
    tracked_moby_slot_clear(oldest_slot);
    tracked_moby_slot_set(oldest_slot, moby, new_id);
    return new_id;
}
