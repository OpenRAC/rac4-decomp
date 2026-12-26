/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00130210 (NTSC-U func_00130210, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad0[0x184];
    int picture_structure;
    int f188;
} MpegDecoder;

/* Derives the dual-prime motion vectors from a decoded vector and its differential: two pairs
   for a frame picture, one for a field picture. */
void mpeg_dual_prime_vector(MpegDecoder *decoder, int *vectors, int *dmvector, int mv_x, int mv_y)
{
    if (decoder->picture_structure == 3) {
        if (decoder->f188) {
            vectors[0] = ((mv_x + (mv_x > 0)) >> 1) + dmvector[0];
            vectors[1] = ((mv_y + (mv_y > 0)) >> 1) + dmvector[1] - 1;
            vectors[2] = ((3 * mv_x + (mv_x > 0)) >> 1) + dmvector[0];
            vectors[3] = ((3 * mv_y + (mv_y > 0)) >> 1) + dmvector[1] + 1;
        } else {
            vectors[0] = ((3 * mv_x + (mv_x > 0)) >> 1) + dmvector[0];
            vectors[1] = ((3 * mv_y + (mv_y > 0)) >> 1) + dmvector[1] - 1;
            vectors[2] = ((mv_x + (mv_x > 0)) >> 1) + dmvector[0];
            vectors[3] = ((mv_y + (mv_y > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        vectors[0] = ((mv_x + (mv_x > 0)) >> 1) + dmvector[0];
        vectors[1] = ((mv_y + (mv_y > 0)) >> 1) + dmvector[1];
        if (decoder->picture_structure == 1) {
            vectors[1]--;
        } else {
            vectors[1]++;
        }
    }
}
