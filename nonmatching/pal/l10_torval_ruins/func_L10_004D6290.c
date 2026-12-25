/* PAL near miss. BYTES 149/416 (62 words differ).
 * Check: python3 tools/check_func.py --version pal func_L10_004D6290 nonmatching/pal/l10_torval_ruins/func_L10_004D6290.c --diff */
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

extern Path *D_00294440[];

#define LENGTH(path, i) (((Node *)(path))[(i) + 1].length)

/* Tells which way round a closed path is the shorter one from the current place to a given one: 1 forwards, -1 backwards. */
s32 func_L10_004D6290(Moby *moby, f32 target) {
    Vars *vars = moby->vars;
    Path *path = D_00294440[vars->path];
    s32 last, i, n;
    f32 part, back, ahead;

    for (n = 0; n < path->count; n++) {
    }
    last = (s32)target;
    i = (s32)vec_w(vars->place);
    part = vec_w(vars->place) - i;
    target -= i;
    if (i == last) {
        if (part < target) {
            return -1;
        }
        return 1;
    }
    back = part * LENGTH(path, i);
    i--;
    if (i < 0) {
        i = path->count - 1;
    }
    while (i != last) {
        back += LENGTH(path, i);
        i--;
        if (i < 0) {
            i = path->count - 1;
        }
    }
    back += (1.0f - target) * LENGTH(path, i);
    i = (s32)vec_w(vars->place);
    ahead = (1.0f - part) * LENGTH(path, i);
    i++;
    if (i > path->count - 1) {
        i = 0;
    }
    while (i != last) {
        ahead += LENGTH(path, i);
        i++;
        if (i > path->count - 1) {
            i = 0;
        }
    }
    ahead += target * LENGTH(path, i);
    if (ahead < back) {
        return -1;
    }
    return 1;
}
