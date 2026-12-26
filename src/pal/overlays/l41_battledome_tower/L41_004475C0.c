/* cflags: -fno-cse-follow-jumps */
#include "common.h"

#include "pal/mask_state.h"
#include "names/pal/level_41.h"
#include "names/pal/resident_data.h"

extern s32 is_multiplayer;

/* Check the global enable state and the object's mode. */
s32 func_L41_004475C0(void *arg0)
{
    s32 mode = is_multiplayer;
    register s32 result;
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
