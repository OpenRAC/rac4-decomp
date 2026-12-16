#include "common.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *object;
} Player;

void *func_005285E0(Player *player) {
    return player->object;
}
