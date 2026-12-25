#include "common.h"
#include "names/resident_data.h"

extern u8 *match_setup;
extern s32 D_172160[];

/* Returns 1 when some occupied slot of the game room holds this player id, or when the id is the
   local player's and a slot is occupied; 0 otherwise. */
s32 func_L00_0073A230(void *arg0, s32 id)
{
    u8 *room = match_setup;
    s32 *slot_ids;
    u8 *slot_client;
    s32 i;
    if (room != 0) {
        i = 0;
        slot_client = room + 0x104;
        slot_ids = (s32 *)(room + 0x174);
        for (; i < 10; i++, slot_ids++) {
            if (slot_client[i] != 0xFF) {
                if (*slot_ids == id || D_172160[13] == id)
                    return 1;
            }
        }
    }
    return 0;
}
