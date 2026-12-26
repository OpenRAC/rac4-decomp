#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 level_change_get_to(void);
extern s32 level_change_get_from(void);
extern unsigned int tip_seen_bits[];
s32 pending_tip_id = 0;

/* Requests tip or popup number tip_id if its bit is not yet set and the current level change
   matches from_level and to_level (-1 matches any). Returns 1 when requested. */
s32 tip_request_if_unseen(s32 from_level, s32 to_level, u32 tip_id) {
    u32 word_index;

    if ((from_level == -1) || (level_change_get_from() == from_level)) {
        if (to_level != -1) {
            if (level_change_get_to() != to_level) {
                return 0;
            }
        }
        word_index = tip_id >> 5;
        if (tip_seen_bits[word_index] & (1 << (tip_id & 0x1F))) {
            return 0;
        }
        pending_tip_id = tip_id;
        return 1;
    }
    return 0;
}
