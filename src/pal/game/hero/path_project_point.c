#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

/* A 16-byte header (the point count) followed by the points, one quadword each. */
typedef struct {
    s32 count;
    s32 pad[3];
} Path;

extern f32 distance_ignoring_small_height(vu0_q a, vu0_q b, f32 limit);
extern s32 path_step_point_by_distance(Path *path, vu0_q *point, s32 *index, f32 *t, f32 step, s32 wrap);
extern s32 step_index(s32 *count, s32 current, s32 step, s32 wrap);
extern f32 segment_nearest_point_with_height(vu0_q *out, vu0_q *pos, vu0_q *a, vu0_q *b, f32 limit);

/* Projects pos on the path segments around its closest point; returns 0 if none is within step + range. */
s32 path_project_point(Path *path, vu0_q *pos, vu0_q *out, s32 *outIndex, f32 *outDist, s32 wrap, f32 range, f32 step, f32 limit)
{
    vu0_q point;
    s32 index;
    f32 t;
    s32 start;
    s32 end;
    vu0_q candidate;
    f32 best;
    f32 d;
    f32 bestT;
    s32 bestIndex;
    s32 done;

    bestIndex = 0;
    point = ((vu0_q *)path)[1];
    index = 0;
    t = 0.0f;
    best = distance_ignoring_small_height(point, *pos, limit);
    bestT = 0.0f;
    if (path->count == 0) {
        qzero(out);
        return 0;
    }
    do {
        done = path_step_point_by_distance(path, &point, &index, &t, step, wrap);
        d = distance_ignoring_small_height(point, *pos, limit);
        if (d < best) {
            bestIndex = index;
            best = d;
            bestT = t;
        }
    } while (done == 0);
    if (step + range < best) {
        return 0;
    }
    start = bestIndex;
    t = bestT;
    path_step_point_by_distance(path, &point, &start, &t, -step, wrap);
    best = 1e9f;
    t = bestT;
    end = bestIndex;
    path_step_point_by_distance(path, &point, &end, &t, step, wrap);
    end = step_index(&path->count, end, 1, wrap);
    for (index = start; ; index = (index + 1) % path->count) {
        d = distance_ignoring_small_height(((vu0_q *)path)[index + 1], *pos, limit);
        if (d < best) {
            bestIndex = index;
            best = d;
        }
        if (index == end) {
            break;
        }
    }
    best = 1e9f;
    if (bestIndex > 0 || wrap != 0) {
        s32 last = path->count - 1;
        s32 prev = (bestIndex + last) % path->count;
        best = segment_nearest_point_with_height(out, pos, &((vu0_q *)path)[prev + 1], &((vu0_q *)path)[bestIndex + 1], limit);
        *outIndex = prev;
        *outDist = distance_ignoring_small_height(((vu0_q *)path)[prev + 1], *out, 0.0f);
    }
    if (bestIndex < path->count - 1 || wrap != 0) {
        s32 following = (bestIndex + 1) % path->count;
        if (segment_nearest_point_with_height(&candidate, pos, &((vu0_q *)path)[bestIndex + 1], &((vu0_q *)path)[following + 1], limit) < best) {
            *out = candidate;
            *outIndex = bestIndex;
            *outDist = distance_ignoring_small_height(((vu0_q *)path)[bestIndex + 1], *out, 0.0f);
        }
    }
    return 1;
}
