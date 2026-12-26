/* cflags:  -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))

float rand_range_pal(float, float);
void straight_shot_draw_laser(void *, f32);             /* extern */

void straight_shot_draw_laser_if_wide(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xAC), f32 *, 0x2C) > 2.0f) {
        straight_shot_draw_laser(arg0, rand_range_pal(0.3f, 0.5f));
    }
}
