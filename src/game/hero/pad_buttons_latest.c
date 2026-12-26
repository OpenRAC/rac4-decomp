#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct { u8 pad[0x34C]; s32 history_index; s32 pad350; s32 button_history[7]; } PadState;
extern PadState main_pad[];
// Returns the previous entry from a seven-element ring.
s32 pad_buttons_latest(PadState *arg0) {
    if (arg0 != 0) {
        return arg0->button_history[(arg0->history_index + 6) % 7];
    } else {
        return main_pad->button_history[(main_pad->history_index + 6) % 7];
    }
}
