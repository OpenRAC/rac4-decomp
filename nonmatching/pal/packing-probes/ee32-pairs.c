/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef unsigned int Pack128 __attribute__((mode(TI)));

void probe_pairs(Pack128 *out, u32 a, u32 b, u32 c, u32 d)
{
    union { Pack128 packed; u64 pairs[2]; } value;
    value.pairs[0] = (u64)a | ((u64)b << 32);
    value.pairs[1] = (u64)c | ((u64)d << 32);
    *out = value.packed;
}
