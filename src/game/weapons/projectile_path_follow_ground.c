/* cflags: -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q up_direction;
} Moby;

typedef struct Player {
    u8 pad0[0x2F8];
    s16 f2F8;
    u8 pad2FA[0x17E6];
    s32 view_mode;
    u8 pad1AE4[0x140C];
    Moby *moby;
} Player;

typedef struct ProjectilePathSlot {
    vu0_q up;
    f32 f10;
    f32 f14;
    f32 f18;
    Moby *moby;
} ProjectilePathSlot;

extern s32 is_online_game;
extern s32 D_0021EE28;
extern s32 D_0021EE2C;
extern ProjectilePathSlot projectile_path_slots[];
extern Player *local_hero_get(s32);
extern vu0_q gravity_get_direction(vu0_q, s32);

/* The four lanes with their signs changed. */
static __inline__ vu0_q neg_all(vu0_q v) {
    vu0_q r;
    __asm__("vsub.xyzw %0, $vf0, $vf0" : "=j"(r));
    __asm__("vsub.xyzw %0, %0, %1" : "+j"(r) : "j"(v));
    return r;
}

/* Follows the ground normal under an object and turns a direction along with the change. */
void projectile_path_follow_ground(s32 index, vu0_q *direction, vu0_q *point, Player *player) {
    ProjectilePathSlot *slot;
    vu0_q pos, old, q;
    f32 rate;

    if (player == 0) {
        player = local_hero_get(0);
    }
    if (index < 0 || is_online_game == 1) {
        return;
    }
    if (D_0021EE28 == 0) {
        if (D_0021EE2C == 0 && player->f2F8 == 0) {
            return;
        }
    } else if (player->view_mode > 0) {
        return;
    }
    slot = &projectile_path_slots[index];
    if (point != 0) {
        pos = *point;
    } else {
        if (slot->moby == 0) {
            return;
        }
        pos = slot->moby->position;
    }
    rate = 1.0f;
    if (is_online_game == 0) {
        if (player->f2F8 != 0) {
            if (D_0021EE2C != 0) {
                rate = slot->f14;
            } else {
                rate = slot->f18;
            }
        } else if (D_0021EE2C != 0) {
            rate = slot->f14;
        }
        if (D_0021EE28 != 0) {
            rate = slot->f10;
        }
    }
    old = slot->up;
    if (is_online_game == 0 && player->f2F8 != 0 && D_0021EE2C == 0) {
        slot->up = player->moby->up_direction;
    } else {
        slot->up = gravity_get_direction(pos, 1);
    }
    q = vu0_quat_between(old, slot->up, rate);
    *direction = vu0_spin_back(*direction, vu0_scale(q, vu0_root2_x()));
    *direction = vu0_spin(*direction, vu0_scale(neg_all(q), vu0_root2_x()));
}
