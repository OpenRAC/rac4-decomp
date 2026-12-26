#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

u32 memcard_requested_slot = 0;
s32 memcard_request_flags_short = 0;

// Check if arg0 < 5, set globals and return 1, else return 0.
s32 memcard_request_save_slot(u32 arg0) {
    if (arg0 >= 5U) {
        return 0;
    }
    memcard_requested_slot = arg0;
    memcard_request_flags_short |= 0x1000;
    return 1;
}
