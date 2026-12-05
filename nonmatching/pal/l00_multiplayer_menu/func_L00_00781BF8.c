/* PAL SCES_532.85 near miss.
 * SIZE ours 312 / disc 316. The compiler splits off the first match comparison in both searches and fills the
 * selection branch delay slots differently. The menu-state relocation matches.
 * A shared inline search checks the ID in the two active profile lists. The result is 3 for both lists or a
 * fallback match against the current ID, 2 for the first list, 1 for the second and zero otherwise. The
 * existing declaration of D_002234A4 binds to L00 .bss 002234A4.
 * Run python3 tools/check_func.py --version pal func_L00_00781BF8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00781BF8.c --diff.
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct {
    u8 pad00[0x1C];
    s32 id;
} Entry;

typedef struct {
    s32 x00;
    s32 count;
    Entry **entries;
} List;

typedef struct {
    u8 pad00[0x3D0];
    u8 enabled;
    u8 pad3D1[3];
    s32 index;
    u8 pad3D8[0x10];
    List lists[2];
} Profile;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 index;
    u8 pad08[0x20];
    List lists[2];
} OtherProfile;

typedef struct {
    u8 pad00[0x34];
    s32 *own_id;
    OtherProfile *other;
    Profile *profile;
} MenuState;

static inline s32 contains(const List *list, s32 id)
{
    s32 found = 0;
    if (list) {
        s32 i = 0;
        s32 count = list->count;
        if (count > 0) {
            Entry **entries = list->entries;
            for (i = 0; i < count; ++i) {
                if (entries[i]->id == id) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}


s32 func_L00_00781BF8(s32 id)
{
    MenuState *state = D_002234A4;
    List *first = NULL;
    Profile *profile = state->profile;
    s32 *own_id = state->own_id;
    OtherProfile *other = state->other;
    u8 other_enabled;
    s32 in_first;
    s32 in_second;
    s32 result;
    List *second = NULL;

    if (profile->enabled && profile->index >= 0)
        first = &profile->lists[profile->index];
    other_enabled = other->enabled;
    in_first = contains(first, id);
    if (other_enabled && other->index >= 0)
        second = &other->lists[other->index];
    in_second = contains(second, id);
    if (in_first) {
        result = in_second ? 3 : 2;
    } else if (in_second) {
        result = 1;
    } else {
        result = id == *own_id ? 3 : 0;
    }
    return result;
}
