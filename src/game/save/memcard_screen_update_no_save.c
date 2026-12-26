#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 memcard_state[];
extern s32 memcard_request_flags_short;
extern void memcard_screen_set_state(s32);

// Calls `memcard_screen_set_state` with 4, 5 or 0xF depending on the state at 0x1C4 and the fields at 0x8, 0x10 and 0x1CC.
void memcard_screen_update_no_save(void) {
    s32 *p = (s32 *)memcard_state;
    s32 st = p[0x1C4 / 4];

    if (st == 2 && p[0x1CC / 4] < 0) {
        if (p[0x8 / 4] != st) {
            memcard_screen_set_state(4);
        } else if (p[0x10 / 4] != 0) {
            memcard_screen_set_state(5);
        } else if (memcard_request_flags_short & 0x12) {
            memcard_screen_set_state(0xF);
        }
    }
}
