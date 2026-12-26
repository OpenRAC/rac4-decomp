/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct Guber {
    u32 uid;
    s32 owner_uid;
    u8 pad8[0x24];
    u8 claimed;
} Guber;

extern Guber *moby_get_guber(u8 *);
extern s32 uid_matches_local_target(Guber *);
extern s32 guber_uid_type_shift_l41[];
extern s32 guber_uid_type_mask_l41[];
extern s32 local_target_uid;

/* Tells whether this machine owns the object: a claimed type 6 record by its owner, any other by the general test. */
s64 pickup_is_locally_owned(u8 *moby) {
    Guber *guber = moby_get_guber(moby);
    Guber *other;
    s64 result;
    s32 owned;

    if (guber != 0 && ((guber->uid & guber_uid_type_mask_l41[0]) >> guber_uid_type_shift_l41[0]) == 6 && guber->claimed != 0) {
        return guber->owner_uid == local_target_uid;
    }
    other = moby_get_guber(moby);
    result = 0;
    if (other != 0) {
        owned = uid_matches_local_target(other) != 0;
        result = owned;
    }
    return result;
}
