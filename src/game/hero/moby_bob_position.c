/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

extern void position_update_sine_bob(u8 *, f32 *, f32 *, f32, f32, f32);

/* Calls `position_update_sine_bob` on the object's data at +0x10, passing the other arguments through. */
void moby_bob_position(u8 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5) {
    position_update_sine_bob(arg0 + 0x10, arg1, arg2, arg3, arg4, arg5);
}
