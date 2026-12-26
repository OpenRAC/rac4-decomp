/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    f32 position[4];
    u8 pad40[0x40];
} Cuboid;

typedef struct {
    u8 pad0[0xA4];
    s32 lower_cuboid;
    s32 linked_part_indices[2];
} LiftLinkVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    LiftLinkVars *pvars;
    u8 padB0[0x40];
    f32 fF0;
    u8 padF4[0xC];
} Moby;

extern Cuboid *level_cuboids;
extern Moby *moby_array;
extern f32 angle_wrap_floor(f32);
extern void moby_update_bounds(Moby *);

/* Puts the two linked objects at the height of this one and gives them its angle. */
void lift_sync_linked_parts(Moby *moby) {
    LiftLinkVars *vars = moby->pvars;
    Cuboid *low = &level_cuboids[vars->lower_cuboid];
    f32 angle = angle_wrap_floor(vu0_lane_z(moby->position) - low->position[2]);
    s32 i;

    for (i = 0; i < 2; i++) {
        s32 index = vars->linked_part_indices[i];

        if (index != -1) {
            f32 height = vu0_lane_z(moby->position);
            Moby *other = &moby_array[index];

            other->position = vu0_set_z(other->position, vu0_float_x(height));
            other->fF0 = angle;
            moby_update_bounds(other);
        }
    }
}
