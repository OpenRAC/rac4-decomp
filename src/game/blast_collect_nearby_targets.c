/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Info;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Info *moby_class;
    u8 pad28[0xC];
    u16 mode_flags;
    u8 pad36[0xAC - 0x36];
    struct BlastVars *pvars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Hero;

typedef struct BlastVars {
    Moby *targets[8];
    f32 target_distances_squared[8];
    u8 pad40[0x78 - 0x40];
    Hero *owner;
} BlastVars;

extern Moby *found_mobys[];
extern s32 coll_sphere_mobys(vu0_q *, s32, Moby *, s32, f32);

/* Collects the objects of class 5 within 20 units of this one, with their squared distances. */
void blast_collect_nearby_targets(Moby *self) {
    vu0_q saved[1];
    BlastVars *vars = self->pvars;
    s32 count = coll_sphere_mobys(&self->position, 1, self, 0, 20.0f);
    vu0_q v;
    s32 n = 0;
    s32 i;

    for (i = 0; i < count && i < 8; i++) {
        Moby *hit = found_mobys[i];
        if (hit != vars->owner->moby && (hit->mode_flags & 0x1000) && hit != 0 && hit->moby_class != 0 && hit->moby_class->f46 == 5) {
            vars->targets[n] = hit;
            v = vu0_sub_xyz(self->position, hit->position);
            v = vu0_reduce_xyz(vu0_square(v), vu0_ones());
            saved[0] = v;
            vu0_store_x(&vars->target_distances_squared[n], v);
            n++;
        }
    }
}
