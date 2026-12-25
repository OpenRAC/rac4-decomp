/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Clears the two report send times at offsets 0x484 and 0x48C of the network state. */
void func_0015C730(void) {
    u8 *state = online_session_state;

    *(s32 *)(state + 0x48C) = 0;
    *(s32 *)(state + 0x484) = 0;
}
