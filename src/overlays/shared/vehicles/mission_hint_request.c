#include "common.h"
#include "names/level_04.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 current_challenge_id;
extern s32 current_level;
extern u8 level_progress_short[];
s32 message_request_if_not_shown();

/* If the current slot's entry flag at +9 is clear, forward to `message_request_if_not_shown`. */
s32 mission_hint_request(s16 a0, s16 a1, s32 a2) {
    if (current_challenge_id != -1) {
        if (level_progress_short[current_challenge_id * 12 + ((current_level - 1) % 20) * 0x304 + 9] == 0) {
            return message_request_if_not_shown(a0, a1, a2);
        }
    }
    return 0;
}
