#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x2314];
    s32 weapon_equip_state;
    s32 weapon_id;
} Hero;

/* The word at +0x2318 when the state at +0x2314 is 2, else -1. */
s32 hero_get_held_weapon_id(Hero *e) {
    if (e->weapon_equip_state == 2) {
        return e->weapon_id;
    }
    return -1;
}
