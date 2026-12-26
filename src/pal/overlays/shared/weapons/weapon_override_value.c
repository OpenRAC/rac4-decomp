#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    s16 f20;
} Type1;

extern Type1 *weapon_def_get(s32, s32);

void weapon_override_value(s32 arg0, s16 *arg1, s32 arg2) {
    s16 val = arg2;
    s16 cur;
    s32 half;
    s32 diff;
    s32 off;

    off = weapon_def_get(arg0, 0)->f20;
    val -= off;
    cur = *arg1;
    half = cur / 2;
    diff = abs_asm(cur - val);
    if (val > 0) {
        if (val < cur || diff < half) {
            *arg1 = val;
        }
    }
}
