#include "common.h"

typedef struct {
    u8 pad0000[0x2EF0];
    void *moby;
} Hero;

/* Returns the hero's moby. */
void *func_005273E8(Hero *hero) {
    return hero->moby;
}
