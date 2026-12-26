#include "common.h"
#include "vu0.h"
#include "names/level_10.h"
#include "names/levels.h"

/* A closed path: its points, each with the length of its side in w. */
typedef struct {
    s32 count;
    u8 pad4[0xC];
    vu0_q points[1];
} Path;

typedef struct {
    u8 pad000[0x3FC];
    s32 path;
    u8 pad400[0x30];
    vu0_q place;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern Path *level_splines[];

/* The length of side i of a path. */
static __inline__ f32 length_of(Path *path, s32 i) {
    return vu0_lane_w(((vu0_q *)path)[i + 1]);
}

/* Tells which way round a closed path is the shorter one from the current place to a given one: 1 forwards, -1 backwards. */
s32 path_get_shorter_direction_l10(Moby *moby, f32 target) {
    Vars *vars = moby->vars;
    Path *path = level_splines[vars->path];
    s32 last;
    vu0_q place;
    s32 i, k;
    f32 part, rest, back, ahead;

    /* The disc has this loop with nothing in it. */
    for (k = 0; k < path->count; k++) {
    }
    {
        vu0_q now = vars->place;

        last = target;
        i = vec_w(now);
        part = vec_w(now) - i;
        rest = target - i;
        place = now;
    }
    if (i == last) {
        if (part < rest) {
            return -1;
        }
        return 1;
    }
    back = part * length_of(path, i);
    if (--i < 0) {
        i = path->count - 1;
    }
    while (i != last) {
        back += length_of(path, i);
        if (--i < 0) {
            i = path->count - 1;
        }
    }
    back += (1.0f - rest) * length_of(path, i);
    i = vec_w(place);
    ahead = (1.0f - part) * length_of(path, i);
    if (++i > path->count - 1) {
        i = 0;
    }
    while (i != last) {
        ahead += length_of(path, i);
        if (++i > path->count - 1) {
            i = 0;
        }
    }
    ahead += rest * length_of(path, i);
    if (ahead < back) {
        return -1;
    }
    return 1;
}
