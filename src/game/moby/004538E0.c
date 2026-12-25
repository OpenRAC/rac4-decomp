/* cflags: -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"

/* Unpacks a packed value into out as four floats. */
void func_004538E0(vu0_q *out, vu0_q packed) {
    vu0_unpack_shorts(out, packed);
}
