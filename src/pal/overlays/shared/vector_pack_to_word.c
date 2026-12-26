#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

/* Packs a vector into one word: 2x in bits 21-31, 2y in bits 10-20, z in bits 0-9. */
void vector_pack_to_word(vu0_q v, u32 *out)
{
    *out = ((s32)(vec_x(v) + vec_x(v)) << 21) | (((s32)(vec_y(v) + vec_y(v)) & 0x7FF) << 10) |
           ((s32)vec_z(v) & 0x3FF);
}
