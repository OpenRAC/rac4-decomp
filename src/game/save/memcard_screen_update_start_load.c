#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void memcard_screen_set_state(int);
extern u8 memcard_state[];

void *D_0021F160 = 0;
u16 D_0021F16C = 0;

/* Runs the pending callback once, then resets the record at `memcard_state` and calls `memcard_screen_set_state`(0x17). */
void memcard_screen_update_start_load(void) {
    u8 *s0 = memcard_state;

    if (*(s32 *)(s0 + 0x1C4) == 2) {
        if (*(s32 *)(s0 + 0x1CC) < 0) {
            if (D_0021F160 != 0) {
                ((void (*)(int))D_0021F160)(2);
                D_0021F160 = 0;
            }
            *(s32 *)(s0 + 0x1B0) = 0;
            *(u16 *)(s0 + 0x18) = D_0021F16C;
            memcard_screen_set_state(0x17);
        }
    }
}
