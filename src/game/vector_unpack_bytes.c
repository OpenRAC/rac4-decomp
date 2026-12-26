/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* Unpacks a packed value into out as four floats. */
void vector_unpack_bytes(vu0_q *out, u32 packed) {
    vu0_unpack_bytes(out, packed);
}
