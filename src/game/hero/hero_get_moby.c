#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0000[0x2EF0];
    void *moby;
} Hero;

/* Returns the hero's moby. */
void *hero_get_moby(Hero *hero) {
    return hero->moby;
}
