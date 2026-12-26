#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 message_state_short_view[];
#define D_23F280 (D_23F280_[0])

// Initialize global struct fields
void message_set_mode(s32 arg0) {
    message_state_short = arg0;
    *(s32 *)((u32)&message_state_short + 4) = 0;
}
