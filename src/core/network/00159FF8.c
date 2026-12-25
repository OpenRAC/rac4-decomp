/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

struct S {
    u8 pad[0x2B4];
    s32 f2B4;
};
extern struct S online_session_state;

/* Sets the callback stored at offset 0x2B4 of the network state and returns the previous one; it
   runs when a network wait begins. */
s32 func_00159FF8(s32 callback) {
    struct S *state = &online_session_state;
    s32 previous = state->f2B4;
    state->f2B4 = callback;
    return previous;
}
