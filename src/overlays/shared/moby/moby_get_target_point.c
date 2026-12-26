/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
} Moby;

typedef struct {
    u8 pad00[0x25D4];
    s32 mode;
} Player;

typedef struct {
    u8 pad00[0x14];
    f32 height;
} ObjectInfo;

extern ObjectInfo *moby_get_damage_vars(Moby *);
extern void hero_apply_gravity(f32, Player *, vu0_q *, const vu0_q *);

/* Returns the point to aim at on a moby: its position offset by the height its object data
   gives, along the player's frame when a player is passed, else straight up. Returns zero for no
   moby or one being removed. */
vu0_q moby_get_target_point(Moby *moby, Player *player)
{
    vu0_q position;
    ObjectInfo *info;
    f32 offset;

    if (!moby || moby->state == 0xFE || moby->state == 0xFD)
        return 0;

    position = moby->position;
    info = moby_get_damage_vars(moby);
    if (info) {
        if (player) {
            offset = 0.5f;
            if (player->mode == 12)
                offset = -0.1f;
            offset = -(info->height + offset);
            do {
                hero_apply_gravity(offset, player, &position, &moby->position);
            } while (0);
        } else {
            position = vu0_add_z(position, vu0_from_float(info->height));
        }
    }
    return position;
}
