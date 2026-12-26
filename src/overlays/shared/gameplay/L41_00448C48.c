/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_004490C8();
s32 team_barrier_send_event_0(s32);

/* Sends event 0 to the moby unless a global check returns nonzero. */
void func_L41_00448C48(s32 moby) {
    if (func_004490C8() == 0) {
        team_barrier_send_event_0(moby);
    }
}
