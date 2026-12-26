#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x274];
    s32 category;
} LadderScreen;

/* Returns the id from the network state that the ladder screen looks up: the word at 0x34 of the
   region for player categories, or the word at 0xD8 for the clan category (8). */
s32 mp_ladder_screen_own_id(const LadderScreen *menu)
{
    return menu->category != 8 ? online_session_state_pal.region20.words.f34 : online_session_state_pal.region20.words.fD8;
}
