/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    vu0_q push;
    u8 pad10[4];
    s32 flags;
    u8 pad18;
    u8 f19;
} DamageRecord;

extern s32 is_online_game;

/* Sets the push of a hit from one object towards another, and marks it as strong. */
void homing_device_set_hit_push(Moby *from, Moby *to, DamageRecord *hit, s32 strong) {
    if (is_online_game == 0) {
        vu0_q start = from->position;
        vu0_q direction = vu0_sub_xyz(to->position, start);

        vu0_normalize(&direction);
        hit->push = vu0_scale_xyz(vu0_scale_xyz(direction, vu0_float_x(hit->f19)), vu0_const_x(0x3DA3D70B));
    }
    if (strong > 0) {
        hit->flags |= 0x20;
    }
}
