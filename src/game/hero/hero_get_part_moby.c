#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x22F0];
    void *weapon_moby;
    u8 pad22F4[0xF0];
    void *f23E4;
    u8 pad23E8[0xB08];
    void *moby;
} Hero;

/* Returns the object that carries the hero's part: 0 the hero's own, 1 and 2 the two others. */
void *hero_get_part_moby(Hero *hero, s32 which) {
    if (which == 0) {
        return hero->moby;
    }
    if (which == 1) {
        return hero->f23E4;
    }
    if (which == 2) {
        return hero->weapon_moby;
    }
    return 0;
}
