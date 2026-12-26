#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0xF4];
    u8 active;
} Inner;

typedef struct Moby {
    char pad0[0xAC];
    Inner *vars;
} Moby;

extern void moby_set_state_level(void *a, s32 b, s32 c);

/* Deactivates the target: clears the flag at pvars+0xF4 and returns to state 1. */
void station_target_deactivate(Moby *moby) {
    moby->vars->active = 0;
    moby_set_state_level(moby, 1, -1);
}
