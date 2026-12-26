#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    char f00[0x10];
    u128 position;
} Moby;

typedef struct {
    char f00[0xD4];
    f32 facing_yaw;
} Mover;

extern void *moby_get_motion_vars(void);
extern s32 moby_mover_update(void *a0, u128 a1, s32 a2, f32 a3, f32 a4);

/* looks up the global actor object and forwards a float-driven effect request */
s32 moby_mover_hold_position(Moby *arg0) {
    Mover *temp_v0 = (Mover *)moby_get_motion_vars();
    if (temp_v0 == NULL) {
        return 0;
    }
    return moby_mover_update(arg0, arg0->position, 0, 0.0f, temp_v0->facing_yaw);
}
