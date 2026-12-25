#include "common.h"
#include "names/game.h"

typedef struct Obj {
    char pad0[0x20];
    u8 f20;
    char pad21[0x47];
    u8 f68;
    u8 f69;
    u16 f6A;
    char pad6C[0x52];
    u8 fBE;
} Obj;

/* Changes a moby's state at +0x20, saving the previous one and clearing the state timer; type,
   when not -1, is stored as well. */
void moby_set_state(Obj *moby, u8 state, s32 type) {
    u8 flags = moby->fBE & 0xFE;
    u8 old_state = moby->f20;
    moby->f20 = state;
    moby->f68 = old_state;
    moby->f6A = 0;
    moby->fBE = flags;
    if (type != -1) {
        moby->f69 = type;
        moby->fBE = flags & 0xFD;
    }
}
