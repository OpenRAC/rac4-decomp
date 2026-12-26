#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern f32 D_L01_00222C88;
extern f32 D_L01_00222C8C;
extern s32 D_L01_0021E8A4;
extern s32 coop_campaign_active_l01;
extern f32 hero_get_nearest_distance(void *object);

/* Updates the elapsed value of the player's record and returns a rating from 1 to 5, which drops
   as two load fractions, the mode and that value rise. */
s32 effect_detail_rate_for_player(void *object) {
    u8 *obj = object;
    u8 *probe;
    u8 *link;
    s32 blocked = 0;
    f32 metric;
    f32 field;
    s32 status;
    s32 mode;

    probe = *(u8 **)(obj + 0x2EF0);
    if (probe == NULL || probe[0x31] != 0) {
        blocked = 1;
    }
    link = *(u8 **)(obj + 0x2EF0);
    if (link != NULL) {
        if (obj[0x266D] != 0) {
            *(f32 *)(obj + 0x2654) = 0.0f;
        } else {
            *(f32 *)(obj + 0x2654) = hero_get_nearest_distance(link);
        }
    }

    status = 5;
    if (D_L01_00222C8C >= 0.99f || D_L01_00222C88 >= 0.99f || (!blocked && *(f32 *)(obj + 0x2654) > 5.0f))
        return 1;
    metric = D_L01_00222C8C;
    field = *(f32 *)(obj + 0x2654);
    if (0.93f <= metric) {
        status = 4;
    }
    if (0.98f <= metric) {
        status--;
    }
    mode = D_L01_0021E8A4;
    if (mode == 1) {
        status--;
    }
    if (mode == 0) {
        if (coop_campaign_active_l01 == 1) {
            status -= 2;
        }
    }
    if (10.0f <= field) {
        status--;
    }
    if (25.0f <= field) {
        status--;
    }
    return status > 0 ? status : 1;
}
