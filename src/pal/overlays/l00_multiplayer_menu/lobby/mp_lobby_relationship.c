/* RAC3 reference: OpenRAC/rac3-decomp func_L39_006DE548. */
#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x1C];
    s32 id;
} Entry;

typedef struct {
    u8 pad00[4];
    s32 count;
    Entry **entries;
} List;

typedef struct {
    u8 pad00[0x3D0];
    u8 enabled;
    u8 pad3D1[3];
    s32 index;
    u8 pad3D8[0x10];
    List lists[0];
} Profile;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 index;
    u8 pad08[0x20];
    List lists[0];
} OtherProfile;

typedef struct {
    u8 pad00[0x34];
    s32 *own_id;
    OtherProfile *other;
    Profile *profile;
} MenuState;

/* Returns how an account relates to the local player: bit 1 for a member of the first list, bit
   0 for the second, both if in both or if it is the local account without being listed. */
s32 mp_lobby_relationship(s32 id)
{
    const MenuState *state = mp_session_pal;
    const Profile *profile = state->profile;
    const OtherProfile *other = state->other;
    const s32 *own_id = state->own_id;
    const List *first;
    const List *second;
    s32 found_first;
    s32 found_second;
    s8 in_first;
    s8 in_second;
    s32 i;
    s32 result;
    u8 other_enabled;
    found_first = 0;
    first = NULL;
    if (profile->enabled != 0 && profile->index >= 0) {
        first = &profile->lists[profile->index];
    }
    other_enabled = other->enabled;
    if (first != NULL) {
        for (i = 0; i < first->count; i++) {
            if (first->entries[i]->id == id) {
                found_first = 1;
                break;
            }
        }
    }
    in_first = found_first;

    found_second = 0;
    second = NULL;
    if (other_enabled != 0 && other->index >= 0) {
        second = &other->lists[other->index];
    }
    if (second != NULL) {
        for (i = 0; i < second->count; i++) {
            if (second->entries[i]->id == id) {
                found_second = 1;
                break;
            }
        }
    }
    in_second = found_second;

    if (in_first != 0) {
        result = in_second != 0 ? 3 : 2;
    } else if (in_second != 0) {
        result = 1;
    } else {
        result = id == *own_id ? 3 : 0;
    }
    return result;
}
