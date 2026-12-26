/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct { u8 pad0[0x50]; void *f50; u8 pad54[0x470 - 0x54]; } Camera;
extern Camera cameras[];

/* Set the player value directly, start an interpolation, or supply all four values. */
void camera_set_fov(s32 recordIndex, s32 duration, s32 selector, f32 x, f32 y, f32 z, f32 w)
{
    u8 *record = (u8 *)&cameras[recordIndex];

    switch (selector) {
    case 0:
        *(f32 *)(record + 0x434) = x;
        record[0x449] = 1;
        record[0x448] = 0;
        return;
    case 1:
    case 2:
        if (duration == 0) {
            *(f32 *)(record + 0x434) = x;
            record[0x448] = 0;
        } else {
            f32 previous = *(f32 *)(record + 0x438);
            f32 reciprocal;

            record[0x448] = (u8)selector;
            reciprocal = 1.0f / (f32)duration;
            *(f32 *)(record + 0x450) = previous;
            *(s16 *)(record + 0x44A) = (s16)duration;
            *(f32 *)(record + 0x44C) = reciprocal;
        }
        record[0x449] = 1;
        return;
    case 3:
        record[0x448] = (u8)selector;
        *(f32 *)(record + 0x434) = x;
        record[0x449] = 1;
        *(f32 *)(record + 0x43C) = y;
        *(f32 *)(record + 0x440) = z;
        *(f32 *)(record + 0x444) = w;
        return;
    default:
        return;
    }
}
