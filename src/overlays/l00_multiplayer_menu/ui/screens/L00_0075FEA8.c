#include "common.h"
#include "profile_00172160.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x274];
    s32 f274;
} Type1;

/* Returns the id from the network state that the ladder screen looks up: the word at 0x34 of the
   region for player categories, or the word at 0xD8 for the clan category (8). */
s32 func_L00_0075FEA8(const Type1 *menu)
{
    return menu->f274 != 8 ? online_session_state.region20.words.f34 : online_session_state.region20.words.fD8;
}
