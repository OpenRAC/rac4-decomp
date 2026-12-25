/* Not matching yet: SIZE ours 408 / disc 416 (tools/try_func.py func_L10_004D4850 --diff). Not part of the build. */
/* */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    f32 length;
} Node;

typedef struct {
    s32 count;
    u8 pad04[0xC];
    Node nodes[1];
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

extern Path *D_002943C0[];

static __inline__ f32 length_of(Path *path, s32 i) {
    return ((Node *)path)[i + 1].length;
}

/* Tells which way round a closed path is the shorter one from the current place to a given one: 1 forwards, -1 backwards. */
s32 func_L10_004D4850(Moby *moby, f32 target) {
    Vars *vars = moby->vars;
    Path *path = D_002943C0[vars->path];
    s32 last;
    vu0_q place;
    s32 i, count;
    f32 part, back, ahead;

    for (i = path->count; i > 0; i--) {
    }
    place = vars->place;
    last = target;
    i = vec_w(place);
    target -= i;
    part = vec_w(place) - i;
    if (i == last) {
        if (part < target) { return -1; } return 1;
    }
    count = path->count;
    back = part * length_of(path, i);
    i--;
    if (i < 0) {
        i = count - 1;
    }
    while (i != last) {
        back += length_of(path, i);
        i--;
        if (i < 0) {
            i = count - 1;
        }
    }
    back += (1.0f - target) * length_of(path, i);
    i = vec_w(place);
    ahead = (1.0f - part) * length_of(path, i);
    i++;
    if (i > count - 1) {
        i = 0;
    }
    while (i != last) {
        ahead += length_of(path, i);
        i++;
        if (i > count - 1) {
            i = 0;
        }
    }
    ahead += target * length_of(path, i);
    if (ahead < back) { return -1; } return 1;
}
