#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern s32 recent_weapons[][3];
extern s32 D_00222010;
extern void copy_aligned(void *, const void *, s32);
extern s32 int_wrap_range(s32 *, s32, s32, s32);
/* Refills the first count recent weapons with random picks, with repeats possible, from their
   previous values. */
void recent_weapons_shuffle(s32 player, s32 count, s32 seed)
{
    s32 values[3];
    s32 *p = recent_weapons[player];
    s32 i;
    copy_aligned(values, p, count * 4);
    for (i = 0; i < count; i++) {
        *p++ = values[int_wrap_range(&D_00222010, i + seed, 0, count - 1)];
    }
}
