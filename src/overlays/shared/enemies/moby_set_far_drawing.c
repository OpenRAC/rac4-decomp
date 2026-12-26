/* cflags: -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0xC];
    f32 radius;
    union {
        vu0_q position;
        f32 at[4];
    } p;
    u8 pad20[0x11];
    u8 active;
    u8 pad32[4];
    u16 flags;
    u8 pad38[0x76 - 0x38];
    s8 range;
    u8 pad77;
    f32 lift;
    f32 scale;
} Moby;

typedef struct {
    u8 pad0000[0x2FEA];
    u8 view;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

typedef struct {
    vu0_q position;
    u8 pad010[0x460];
} View;

extern s32 *hero_count_ptr;
extern Player hero_list_full[];
extern View cameras[];
extern s32 moby_update_ground_shadow(Moby *);

/* The square of the distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q way = vu0_sub_xyz(a, b);

    saved[0] = vu0_sum_slot_xyz(vu0_mul(way, way), vu0_ones(), saved);
    return vu0_read_x(saved[0]);
}

/* How many players' views are drawn. */
static __inline__ s32 view_count(void) {
    return *hero_count_ptr;
}

/* Sets how an object is drawn from afar: 0 when it is off or no view is within the range. */
s32 moby_set_far_drawing(Moby *moby, f32 range, f32 height, f32 scale) {
    if (moby->active == 0) {
        return 0;
    }
    if (range > 0.0f) {
        f32 limit = range * range;
        f32 nearest = limit + 1.0f;
        s32 i = 0;
        Player *player = hero_list_full;

        while (i < view_count()) {
            f32 distance = distance2(cameras[player->view].position, moby->p.position);

            nearest = distance < nearest ? distance : nearest;
            i++;
            player = &hero_list_full[i];
        }
        if (nearest > limit) {
            return 0;
        }
    }
    if ((moby->flags & 0x40) || height <= 0.0f) {
        if (moby_update_ground_shadow(moby) == 0) {
            return 0;
        }
        if (scale > 0.0f && moby->scale > 0.0f) {
            moby->scale = scale;
        }
    } else {
        moby->lift = height - vu0_lane_z(moby->p.position);
        if (scale > 0.0f) {
            moby->scale = scale;
        } else {
            moby->scale = moby->radius * 0.000244140625f;
            moby->scale = moby->scale > 0.2f ? moby->scale : 0.2f;
        }
    }
    moby->range = (s32)(range * 15.0f) >> 4;
    return 1;
}
