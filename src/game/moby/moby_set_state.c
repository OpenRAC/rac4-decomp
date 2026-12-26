#include "common.h"
#include "names/game.h"

typedef struct Obj {
    char pad0[0x20];
    u8 state;
    char pad21[0x47];
    u8 previous_state;
    u8 f69;
    u16 state_frames;
    char pad6C[0x52];
    u8 fBE;
} Obj;

/* Changes a moby's state at +0x20, saving the previous one and clearing the state timer; type,
   when not -1, is stored as well. */
void moby_set_state(Obj *moby, u8 state, s32 type) {
    u8 flags = moby->fBE & 0xFE;
    u8 old_state = moby->state;
    moby->state = state;
    moby->previous_state = old_state;
    moby->state_frames = 0;
    moby->fBE = flags;
    if (type != -1) {
        moby->f69 = type;
        moby->fBE = flags & 0xFD;
    }
}
