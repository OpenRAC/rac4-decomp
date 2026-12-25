/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef unsigned int Pack128 __attribute__((mode(TI)));

void probe_words(Pack128 *out, u32 a, u32 b, u32 c, u32 d)
{
    union { Pack128 packed; u32 words[4]; } value;
    value.words[0] = a;
    value.words[1] = b;
    value.words[2] = c;
    value.words[3] = d;
    *out = value.packed;
}
