#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x26E4];
    u8 *weapon_inventory;
} PickupPlayer;

extern void *local_hero_get(s32 arg0);
extern s32 rand_int(s32 a0, s32 a1);
extern s32 weapon_is_owned_ntsc(u8 *a0, s32 a1);

/* Starting at the offset `rand_int`(0, 20) returns, scan the 20 slots modulo 20 and return the
   first one not in the skip list for which `weapon_is_owned_ntsc` is nonzero; zero when none is. */
s32 weapon_pickup_choose_random_weapon(void)
{
    PickupPlayer *player = local_hero_get(0);
    s32 start = rand_int(0, 20);
    s32 i;
    s32 slot;

    for (i = 0; i < 20; i++) {
        slot = (i + start) % 20;
        switch (slot) {
        case 0:
        case 1:
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 19:
            continue;
        }
        if (weapon_is_owned_ntsc(player->weapon_inventory, slot) != 0) {
            return slot;
        }
    }
    return 0;
}
