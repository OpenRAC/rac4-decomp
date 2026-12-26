#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x8];
    s32 f8;
    s32 fC;
    u8 pad10[0x8];
    s16 f18;
    u8 pad1A[0x6];
    s32 f20;
    u8 pad24[0x1C4 - 0x24];
    s32 f1C4;
    u8 pad1C8[0x4];
    s32 f1CC;
    s32 f1D0;
    s32 f1D4;
} State;

extern State memcard_state_pal;
extern void memcard_screen_set_state(s32 state);
extern void memcard_request_clear(s32);

void memcard_screen_update_wait_check(void) {
    if (memcard_state_pal.f1C4 == 2 && memcard_state_pal.f1CC < 0) {
        if (memcard_state_pal.f1D4 != 0) {
            memcard_request_clear(0);
            memcard_screen_set_state(0xE);
        } else if (memcard_state_pal.f8 != 2) {
            memcard_screen_set_state(4);
        } else if (memcard_state_pal.f18 == -2) {
            if (memcard_state_pal.fC + memcard_state_pal.f20 < 400) {
                memcard_screen_set_state(0x15);
            } else {
                memcard_screen_set_state(0xE);
            }
        } else if (memcard_state_pal.f18 >= -1) {
            memcard_screen_set_state(0x12);
        }
    }
}
