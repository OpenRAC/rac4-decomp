#include "common.h"
#include "names/levels.h"

void moby_free_glow_rings();
void func_L01_006B3FE8(void *);

typedef struct { u8 pad0[0x20]; u8 state; } Moby;

// In state 5 (+0x20) run `moby_free_glow_rings` and func_L01_006B3FE8.
void respawn_pickup_free_glow_rings(Moby *object) {
    if (object->state == 5) {
        moby_free_glow_rings();
        func_L01_006B3FE8(object);
    }
}
