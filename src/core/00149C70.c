/* cflags: -fno-opt-stack -G0 */
#include "common.h"
#include "vu0.h"

extern void func_0014A128(u32, const f32 *, u32, f32 *);
extern void func_00149F88(const f32 *in, const f32 *table, s32 index, f32 *out);
extern s32 func_0014A050(const s32 *list, s32 length, s32 value);
extern s32 func_0014A0B8(const f32 *, const f32 *, s32);
extern void func_00149FD8(const f32 *in, const f32 *table, s32 index, f32 *out);
void func_00149E60(const f32 *point, const f32 *table, s32 count, s32 *nearest, s32 k);
extern const f32 D_001A1948;

/* func_00149C70: Choose the closest reconstruction of point from the two codebooks. Try the
 * nearest candidates among coarseCount entries in coarse. Use rotation to align each residual and
 * list to select special or regular, with specialCount or fineCount entries. Write both indices
 * to codes and replace point with the reconstruction. */
void func_00149C70(s32 *codes, f32 *point, s32 candidates, s32 coarseCount, const f32 *coarse,
                   const f32 *rotation, s32 fineCount, const f32 *regular, const f32 *special,
                   s32 specialCount, const s32 *list)
{
    s32 nearest[4];
    f32 center[2];
    f32 offset[2];
    f32 local[4];
    f32 bestCenter[2];
    f32 best = D_001A1948;
    const f32 *fine;
    s32 candidate;
    s32 coarseCode;
    s32 fineCode;
    f32 distance;

    func_00149E60(point, coarse, coarseCount, nearest, candidates);
    for (candidate = 0; candidate < candidates; candidate++) {
        coarseCode = nearest[candidate];
        func_0014A128(coarseCode, coarse, coarseCount, center);
        offset[0] = point[0] - center[0];
        offset[1] = point[1] - center[1];
        func_00149F88(offset, rotation, coarseCode, local);
        fine = func_0014A050(list, specialCount, coarseCode) == 1 ? special : regular;
        fineCode = func_0014A0B8(local, fine, fineCount);
        func_0014A128(fineCode, fine, fineCount, local);
        func_00149FD8(local, rotation, coarseCode, offset);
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
