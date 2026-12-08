#include "common.h"
#include "vu0.h"

/* A 16-byte header (the point count) followed by the points, one quadword each. */
typedef struct {
    s32 count;
    s32 pad[3];
} Path;

extern f32 func_004963D0(vu0_q a, vu0_q b, f32 limit);
extern s32 func_00496170(Path *path, vu0_q *point, s32 *index, f32 *t, f32 step, s32 wrap);
extern s32 func_004954C0(s32 *count, s32 current, s32 step, s32 wrap);
extern f32 func_004967E8(vu0_q *out, vu0_q *pos, vu0_q *a, vu0_q *b, f32 limit);

/* Projects pos on the path segments around its closest point; returns 0 if none is within step + range. */
s32 func_00496C10__pal(Path *path, vu0_q *pos, vu0_q *out, s32 *outIndex, f32 *outDist, s32 wrap, f32 range, f32 step, f32 limit)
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
    best = func_004963D0(point, *pos, limit);
    bestT = 0.0f;
    if (path->count == 0) {
        qzero(out);
        return 0;
    }
    do {
        done = func_00496170(path, &point, &index, &t, step, wrap);
        d = func_004963D0(point, *pos, limit);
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
    func_00496170(path, &point, &start, &t, -step, wrap);
    best = 1e9f;
    t = bestT;
    end = bestIndex;
    func_00496170(path, &point, &end, &t, step, wrap);
    end = func_004954C0(&path->count, end, 1, wrap);
    for (index = start; ; index = (index + 1) % path->count) {
        d = func_004963D0(((vu0_q *)path)[index + 1], *pos, limit);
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
        best = func_004967E8(out, pos, &((vu0_q *)path)[prev + 1], &((vu0_q *)path)[bestIndex + 1], limit);
        *outIndex = prev;
        *outDist = func_004963D0(((vu0_q *)path)[prev + 1], *out, 0.0f);
    }
    if (bestIndex < path->count - 1 || wrap != 0) {
        s32 following = (bestIndex + 1) % path->count;
        if (func_004967E8(&candidate, pos, &((vu0_q *)path)[bestIndex + 1], &((vu0_q *)path)[following + 1], limit) < best) {
            *out = candidate;
            *outIndex = bestIndex;
            *outDist = func_004963D0(((vu0_q *)path)[bestIndex + 1], *out, 0.0f);
        }
    }
    return 1;
}
