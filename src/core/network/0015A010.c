/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

struct S {
    u8 pad[0x2B8];
    s32 f2B8;
};
extern struct S online_session_state;

/* Sets the callback stored at offset 0x2B8 of the network state and returns the previous one; it
   runs on each pass of a network wait. */
s32 func_0015A010(s32 callback) {
    struct S *state = &online_session_state;
    s32 previous = state->f2B8;
    state->f2B8 = callback;
    return previous;
}
