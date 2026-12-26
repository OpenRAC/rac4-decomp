/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 id;
    s32 stamp;
} Entry;

extern Entry rocket_slot_reservations[];
extern s32 online_session_state[];

/* Drops the reservation of a slot if it was made within the last 2000 time units. */
void homing_rocket_slot_unreserve(s32 slot)
{
    Entry *entry;
    s32 index;

    for (index = 0, entry = rocket_slot_reservations; index < 8; ++index, ++entry) {
        if (entry->id == slot && (s32)((u32)online_session_state[0x218 / sizeof(s32)] - 2000U) < entry->stamp) {
            entry->id = -1;
            return;
        }
    }
}
