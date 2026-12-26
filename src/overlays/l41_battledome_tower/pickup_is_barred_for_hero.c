/* cflags: -fno-cse-follow-jumps */
#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x3C];
    u32 mask3C;
} PalMaskState;

extern u8 *match_setup_l00;
extern void *match_rules;

extern s32 is_multiplayer;

/* Check the global enable state and the object's mode. */
s32 pickup_is_barred_for_hero(void *arg0)
{
    s32 mode = is_multiplayer;
    s32 result;
    if (mode != 1 || ((u8 *)match_rules)[0x32] == 0) {
        return 0;
    }
    result = mode;
    if (arg0 == NULL) {
        result = 0;
        return result;
    }
    if (*(s32 *)((u8 *)arg0 + 0x2F14) != 1) {
        result = 0;
    }
    return result;
}
