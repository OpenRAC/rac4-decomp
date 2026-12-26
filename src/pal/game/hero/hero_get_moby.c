#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *object;
} Player;

void *hero_get_moby(Player *player) {
    return player->object;
}
