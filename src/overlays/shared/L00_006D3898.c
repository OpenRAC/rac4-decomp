#include "common.h"

typedef struct {
    u8 pad0000[0x2EF0];
    void *moby;
} Hero;

/* Returns the hero's moby. */
void *func_L00_006D3898(Hero *hero) {
    return hero->moby;
}
