/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s16 dnas_swap_halfword_bytes(s32);

// Fill two 16-bit fields of the object at +0 and +2 from `dnas_swap_halfword_bytes` and return 4.
s32 dnas_write_version(void *arg0) {
    *(s16 *)((char *)arg0 + 0x0) = dnas_swap_halfword_bytes(2);
    *(s16 *)((char *)arg0 + 0x2) = dnas_swap_halfword_bytes(5);
    return 4;
}
