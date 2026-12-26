/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class;
    u8 pad28[8];
    u8 alpha;
    u8 f31;
    s16 distance;
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xC0 - 0x74];
    vu0_q basis[3];
} Moby;

extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);

/* Makes the flat object that lies before another one and stands with its back to it. */
Moby *door_spawn_flat_part(Moby *owner) {
    Moby *moby = moby_spawn(0x24F3, 0);

    if (moby != 0) {
        vu0_q *basis = owner->basis;
        vu0_q ahead;
        vu0_q twelfth = vu0_const_x(0x3DAAAAAB);

        moby->flags |= 0x107;
        moby->f31 = 0;
        moby->distance = 0;
        moby->alpha = 0;
        moby->scale = moby->class->scale * 12.0f;
        moby->basis[0] = vu0_scale_xyz(vu0_scale_xyz(basis[1], vu0_const_x(0x3FC00000)), twelfth);
        moby->basis[1] = vu0_scale_xyz(vu0_scale_xyz(vu0_neg_xyz(owner->basis[0]), vu0_const_x(0x40E00000)), twelfth);
        moby->basis[2] = basis[2];
        ahead = vu0_scale_xyz(owner->basis[0], vu0_const_x(0x40600000));
        moby->position = vu0_add_xyz(owner->position, ahead);
        moby->position = vu0_add_z(moby->position, vu0_const_x(0x40C00000));
        moby_update_bounds(moby);
    }
    return moby;
}
