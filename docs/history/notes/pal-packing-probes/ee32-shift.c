/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef unsigned int Pack128 __attribute__((mode(TI)));

void probe_shift(Pack128 *out, u32 a, u32 b, u32 c, u32 d)
{
    *out = (Pack128)a | ((Pack128)b << 32)
           | ((Pack128)c << 64) | ((Pack128)d << 96);
}
