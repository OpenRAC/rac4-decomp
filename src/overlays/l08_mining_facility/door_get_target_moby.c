/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    s32 *pvars;
    u8 padB0[0x50];
} Moby;

extern s32 moby_list;
extern void moby_set_state(void *, s32, s32);

/* Returns the moby at the given index of the moby table. */
static __inline__ Moby *object(s32 index) {
    return (Moby *)(moby_list + (index << 8));
}

/* Returns the horizontal distance between two points. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(offset, offset)), saved));
}

/* Gives the object behind a door: the door itself until the place comes within five units and opens it. */
Moby *door_get_target_moby(Moby *moby, vu0_q *place) {
    s32 *vars = moby->pvars;
    s32 i;

    if (moby == NULL) {
        return NULL;
    }
    if (moby->state == 2) {
        return object(vars[0]);
    }
    if (flat_distance(moby->position, *place) < 5.0f) {
        moby_set_state(moby, 2, -1);
        for (i = 0; i < 2; i++) {
            if (vars[i + 1] != -1) {
                object(vars[i + 1])->pvars[0] = -1;
            }
        }
        return object(vars[0]);
    }
    return moby;
}
