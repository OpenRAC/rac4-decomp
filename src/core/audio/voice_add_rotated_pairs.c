/* cflags: @divpad */
#include "common.h"
#include "names/core.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct PairCodebook {
    s32 unk0;
    Vec2f *coarse_points;
    Vec2f *rotations;
    s32 unkC;
    Vec2f *fine_points;
    Vec2f *special_fine_points;
    s32 special_count;
    s32 *special_indices;
} PairCodebook;

/* Add the complex product of the selected and reference points, scaled by the
 * inverse squared length of the reference point, to the base coordinates. */
void voice_add_rotated_pairs(PairCodebook **tabs, s32 n, s32 *idx, Vec2f *out)
{
    Vec2f p;
    Vec2f *base;
    Vec2f *src;
    Vec2f *point;
    Vec2f *q;
    f32 inv;
    s32 i;
    s32 found;

    base = &tabs[n]->coarse_points[idx[0]];
    out->x = base->x;
    out->y = base->y;
    found = 0;
    for (i = 0; i < tabs[n]->special_count; i++) {
        if (tabs[n]->special_indices[i] == idx[0]) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        src = tabs[n]->special_fine_points;
    } else {
        src = tabs[n]->fine_points;
    }
    point = src + idx[1];
    p.x = point->x;
    p.y = point->y;
    q = &tabs[n]->rotations[idx[0]];
    inv = q->x * q->x + q->y * q->y;
    inv = 1.0f / inv;
    out->x += inv * (p.x * q->x - p.y * q->y);
    out->y += inv * (p.y * q->x + p.x * q->y);
}
