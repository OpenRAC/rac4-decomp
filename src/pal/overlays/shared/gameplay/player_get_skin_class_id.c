#include "common.h"
#include "pal/mask_state.h"
#include "pal/profile_001721E0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 *hero_count_ptr;
extern s32 mp_skin_class_ids[];

// Looks up the value for a slot, adjusting the result when the slot is outside the active category.
s32 player_get_skin_class_id(s32 slot) {
    s32 other = 0;
    s32 minimum = -1;
    s32 index;

    if (*hero_count_ptr >= 2 || *(D_L00_0021E070 + slot + 0x104) != online_session_state_pal.f10) {
        other = 1;
    }
    index = *(D_L00_0021E070 + slot + 0xF0);
    if (index <= minimum) {
        index = 0;
    }

    if (other) {
        if (index >= 20) {
            return mp_skin_class_ids[index] + 1;
        }
        return mp_skin_class_ids[index] + 100;
    }
    return mp_skin_class_ids[index];
}
