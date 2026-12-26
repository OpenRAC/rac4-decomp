#include "common.h"
#include "names/pal/game.h"

s32 hero_get_stick_direction(void);
extern s32 hero_get_step_offset_from_direction(void);
extern s32 hero_get_stick_direction(void);

s32 hero_get_step_offset_from_direction(void) {
    s32 n = 0xA;
    s32 x = hero_get_stick_direction();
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
