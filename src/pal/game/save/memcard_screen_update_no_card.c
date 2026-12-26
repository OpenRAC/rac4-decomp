#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x1CC];
    s32 f1CC;
    s32 f1D0;
} State;

extern s32 memcard_request_flags;
extern State memcard_state_pal;
extern void memcard_screen_set_state(s32 state);

void memcard_screen_update_no_card(void) {
    memcard_state_pal.f1CC = -1;
    memcard_state_pal.f1D0 = -1;
    memcard_request_flags &= ~0x4000;
    memcard_screen_set_state(6);
}
