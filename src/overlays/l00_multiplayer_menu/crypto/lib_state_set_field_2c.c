/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 crypto_lib_state_get();
/* Stores value at offset 0x2C of the library state block and returns the block. */
s32 lib_state_set_field_2c(s32 value) {
    s32 state=crypto_lib_state_get();
    *(s32*)(state+44)=value;
    return state;
}
