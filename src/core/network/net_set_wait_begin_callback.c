/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

struct NetworkState {
    u8 pad[0x2B4];
    s32 wait_begin_callback;
};
extern struct NetworkState online_session_state;

/* Sets the callback stored at offset 0x2B4 of the network state and returns the previous one; it
   runs when a network wait begins. */
s32 net_set_wait_begin_callback(s32 callback) {
    struct NetworkState *state = &online_session_state;
    s32 previous = state->wait_begin_callback;
    state->wait_begin_callback = callback;
    return previous;
}
