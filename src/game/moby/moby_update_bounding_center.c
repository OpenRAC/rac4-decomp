/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct Pull {
    vu0_q *point;
    u8 pad4[0xC];
    struct Pull *next;
    s32 f14;
    f32 weight;
} Pull;

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0x1F];
    vu0_q *anim_sequence;
    u8 pad44[0xC];
    Pull *anim_layers;
    u8 anim_id;
    u8 pad55;
    u8 bounds_anim_id;
    u8 pad57[0x19];
    f32 scale;
    u8 pad74[0xC];
    vu0_q local_center;
    u8 pad90[4];
    u16 f94;
    u8 pad96[2];
    s32 collision;
    u8 pad9C[8];
    u8 grid_cells;
    u8 padA5[0x1B];
    vu0_q basis[3];
} Moby;

extern void moby_grid_update_cells(Moby *, s32);

/* Works out where the middle of an object's bounds is: the centre, pulled towards the points in its list, scaled and
 * turned, plus 1024 times its place. When that takes it to another cell of the grid, it is filed there. */
void moby_update_bounding_center(Moby *moby) {
    vu0_q m[4];
    vu0_q centre;
    vu0_q middle;
    Pull *pull;
    vu0_q *axes;

    if (moby->state & 0x80) {
        return;
    }
    if (moby->anim_id == moby->bounds_anim_id) {
        centre = moby->local_center;
    } else {
        centre = *moby->anim_sequence;
        moby->bounds_anim_id = moby->anim_id;
        moby->local_center = centre;
    }
    for (pull = moby->anim_layers; pull != NULL; pull = pull->next) {
        centre = vu0_add(centre, vu0_scale(vu0_sub(*pull->point, centre), vu0_load_x(pull->weight)));
    }
    axes = moby->basis;
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    vu0_store_unit(&m[3]);
    middle = vu0_turn_self_xyz(vu0_scale(centre, vu0_load_x(moby->scale)), m);
    middle = vu0_add_xyz(middle, vu0_scale_xyz(moby->position, vu0_const_x(0x44800000)));
    moby->f94++;
    moby->bounding_sphere = middle;
    if (moby->collision != 0) {
        s32 r = vec_w(middle);
        s32 x = vec_x(middle);
        s32 y = vec_y(middle);
        s32 cell = ((y + r) >> 14 << 24) | (((x + r) >> 14 & 0xFF) << 16) | ((y - r) >> 6 & 0xFF00) | ((x - r) >> 14 & 0xFF);

        if (cell != moby->grid_cells && !(cell & 0xC0C0)) {
            moby_grid_update_cells(moby, cell);
        }
    }
}
