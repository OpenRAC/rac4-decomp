#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef void (*Fn_335C70)(u8 *);
extern u8 *func_00595DA0(void *);
extern void *coll_hit_moby[];

/* from rac3-decomp's func_L01_00337EA8, constants adapted */
s32 wrench_hit_sound(void) {
    s32 r = 0;
    u8 *v = 0;
    if (coll_hit_moby[0] != 0) {
        v = func_00595DA0(coll_hit_moby[0]);
    }
    if (v != 0) {
        r = v[54] == 1;
    }
    return r;
}
