/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

/* The dot product of x and y. */
static __inline__ f32 dot(const f32 *a, const f32 *b) {
    return a[0] * b[0] + a[1] * b[1];
}

/* Clip a segment to a cylinder of radius 1 and height -1 to 1. Return the entry fraction, or -1 on a miss. */
f32 segment_clip_unit_cylinder(const f32 *first, const f32 *second) {
    f32 entry = 0.0f;
    f32 exit = 1.0f;
    f32 near;
    f32 far;
    f32 difference;
    f32 a = first[2];
    f32 b = second[2];
    f32 aa, bb, ab, qa, qb, qc, disc, root, inverse;

    if (a < b) {
        if (a > exit || b < -1.0f) {
reject:
            return -1.0f;
        }
        difference = b - a;
        if (a < -1.0f)
            near = (-1.0f - a) / difference;
        else
            near = 0.0f;
        if (second[2] > 1.0f)
            far = (1.0f - first[2]) / difference;
        else
            far = 1.0f;
    } else {
        if (b > exit || a < -1.0f)
            goto reject;
        difference = b - a;
        if (a > 1.0f)
            near = (1.0f - a) / difference;
        else
            near = 0.0f;
        if (second[2] < -1.0f)
            far = (-1.0f - first[2]) / difference;
        else
            far = 1.0f;
    }
    if (entry < near)
        entry = near;
    if (far < exit)
        exit = far;
    if (exit < entry)
        goto reject;

    aa = dot(first, first);
    bb = dot(second, second);
    ab = dot(first, second);
    qa = aa + bb - 2.0f * ab;
    qc = aa - 1.0f;
    qb = (ab - aa) + (ab - aa);
    disc = qb * qb - qa * 4.0f * qc;
    if (disc < 0.0f)
        goto reject;
    if (qa == 0.0f)
        goto reject;
    root = sqrt_asm(disc);
    inverse = 0.5f / qa;
    near = aa > 1.0f ? (-qb - root) * inverse : 0.0f;
    far = 1.0f;
    if (bb > 1.0f)
        far = (-qb + root) * inverse;
    if (entry < near)
        entry = near;
    if (far < exit)
        exit = far;
    if (exit < entry)
        return -1.0f;
    return entry;
}
