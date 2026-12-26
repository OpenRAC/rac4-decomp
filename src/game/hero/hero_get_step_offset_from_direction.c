#include "common.h"
#include "names/game.h"

extern s32 hero_get_stick_direction(void *);

/* from rac3-decomp's func_L01_004FF5D8, constants adapted */
s32 hero_get_step_offset_from_direction(void *object) {
    s32 n = 12;
    s32 x = hero_get_stick_direction(object);
    goto test;
zero:
    n = 0;
    goto done;
test:
    if (x == 2)
        goto zero;
done:
    return n;
}
