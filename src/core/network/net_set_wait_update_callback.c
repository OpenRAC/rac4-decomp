/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

struct NetworkState {
    u8 pad[0x2B8];
    s32 wait_update_callback;
};
extern struct NetworkState online_session_state;

/* Sets the callback stored at offset 0x2B8 of the network state and returns the previous one; it
   runs on each pass of a network wait. */
s32 net_set_wait_update_callback(s32 callback) {
    struct NetworkState *state = &online_session_state;
    s32 previous = state->wait_update_callback;
    state->wait_update_callback = callback;
    return previous;
}
