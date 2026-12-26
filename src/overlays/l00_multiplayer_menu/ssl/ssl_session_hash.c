/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004EC800 */

/* Reads the little-endian word at offset 0x48 one byte at a time. */
unsigned long ssl_session_hash(u8 *arg0) {
    return (unsigned long)arg0[0x48] | (u32)(arg0[0x49] << 8) | ((unsigned long)arg0[0x4A] << 16) | ((unsigned long)arg0[0x4B] << 24);
}
