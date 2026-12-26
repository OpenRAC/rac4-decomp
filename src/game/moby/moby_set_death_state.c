#include "common.h"
#include "names/game.h"

extern void *moby_get_reaction_vars(void);
extern void moby_set_state(void *, u8, s32);
/* Callback that puts a moby into the state its hit reaction names, with an alternative for
   reaction kinds 5 and 6 and an optional substate. */
void moby_set_death_state(void *moby) {
    u8 *reaction = moby_get_reaction_vars();
    s32 kind;
    u8 new_state;
    u8 substate;
    if (reaction == 0) return;
    kind = *(s32 *)(reaction + 0x48);
    if (*(u16 *)(reaction + 0x60) != 0) {
        if (kind != 6) kind = 3;
    }
    new_state = reaction[0x15];
    if (new_state == 0xFF) new_state = *(u8 *)((u8 *)moby + 0x20);
    if (kind == 5 || kind == 6) {
        if (reaction[0x16] != 0xFF) new_state = reaction[0x16];
    }
    substate = reaction[0x17];
    if (substate != 0xFF) {
        moby_set_state(moby, new_state, substate);
    } else {
        moby_set_state(moby, new_state, -1);
    }
}
