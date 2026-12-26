#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 flags;
    u8 pad[0x20];
} Entry;

extern Entry D_3094F8[];
extern s32 gui_context_current(void);

/* Clears flag bit 0 of the current player's record in D_003094F8. */
void func_004AFDB8(void) {
    s32 player;
    Entry *state;

    player = gui_context_current();
    state = &D_3094F8[player];
    state->flags = state->flags & ~1;
}
