/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 pad20[0x50];
    f32 scale;
    u8 pad74[0x38];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

typedef struct {
    u8 pad0[0x20];
    vu0_q offset;
    u8 pad30[0x24];
    s32 ignore;
} Contacts;

extern vu0_q coll_hit_pushed_position;
extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);

/* Tests the contact point of the object and moves the object onto the hit. */
s32 moby_debris_ball_collide(Moby *moby) {
    vu0_q point[1];
    Contacts *c = (Contacts *)moby->vars;

    point[0] = vu0_turn(c->offset, moby->matrix);
    point[0] = vu0_add_xyz(point[0], moby->position);
    if (coll_sphere_push(point, 2, c->ignore, *(f32 *)((u8 *)c + 0x2C))) {
        moby->position = vu0_add_xyz(moby->position, vu0_sub_xyz(coll_hit_pushed_position, point[0]));
        return 1;
    }
    return 0;
}
