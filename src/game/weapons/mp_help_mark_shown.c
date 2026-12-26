#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xE0];
    u32 flags[0x40];
} FlagRecord;

extern FlagRecord mp_profiles_short[];
extern s32 local_player_profile_indices_short;

/* Sets a flag for the given bit index in the object's selected record. */
void mp_help_mark_shown(u8 *object, s32 bit)
{
    s32 word;
    s32 shift;
    s32 index;

    if (object[0x266D] != 0) {
        word = bit / 32;
        shift = bit - word * 32;
        index = (*(s32 (**)(u8 *))(*(u8 **)(object + 0x14) + 0x4C))(object);
        mp_profiles_short[(&local_player_profile_indices_short)[index]].flags[word] |= 1u << shift;
    }
}
