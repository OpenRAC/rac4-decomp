/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_read_pair(u32, const f32 *, u32, f32 *);
extern void voice_rotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out);
extern s32 voice_is_special_center(const s32 *list, s32 length, s32 value);
extern s32 voice_nearest_pair(const f32 *, const f32 *, s32);
extern void voice_unrotate_residual(const f32 *in, const f32 *table, s32 index, f32 *out);
void voice_find_nearest_pairs(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k);
extern const f32 voice_pair_quantizer_start_distance;

/* `voice_quantize_value_pair`: Choose the closest reconstruction of point from the two codebooks. Try the
 * nearest candidates among coarseCount entries in coarse. Use rotation to align each residual and
 * list to select special or regular, with specialCount or fineCount entries. Write both indices
 * to codes and replace point with the reconstruction. */
void voice_quantize_value_pair(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                   const f32 *rotation, s32 fineCount, const f32 *regular, const f32 *special,
                   s32 specialCount, const s32 *list)
{
    s32 nearest[4];
    f32 center[2];
    f32 offset[2];
    f32 local[4];
    f32 bestCenter[2];
    f32 best = voice_pair_quantizer_start_distance;
    const f32 *fine;
    s32 candidate;
    s32 coarseCode;
    s32 fineCode;
    f32 distance;

    voice_find_nearest_pairs(point, coarse, coarseCount, nearest, candidates);
    for (candidate = 0; candidate < candidates; candidate++) {
        coarseCode = nearest[candidate];
        voice_read_pair(coarseCode, coarse, coarseCount, center);
        offset[0] = point[0] - center[0];
        offset[1] = point[1] - center[1];
        voice_rotate_residual(offset, rotation, coarseCode, local);
        fine = voice_is_special_center(list, specialCount, coarseCode) == 1 ? special : regular;
        fineCode = voice_nearest_pair(local, fine, fineCount);
        voice_read_pair(fineCode, fine, fineCount, local);
        voice_unrotate_residual(local, rotation, coarseCode, offset);
        center[0] += offset[0];
        center[1] += offset[1];
        distance = dist2_asm(point, center);
        if (distance < best) {
            best = distance;
            codes[0] = coarseCode;
            codes[1] = fineCode;
            bestCenter[0] = center[0];
            bestCenter[1] = center[1];
        }
    }
    point[0] = bestCenter[0];
    point[1] = bestCenter[1];
}
