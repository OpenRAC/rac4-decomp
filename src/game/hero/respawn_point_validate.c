/* cflags: -G0 -mvu0-use-vf0-vf4 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad[0xbc];
    s16 object_class;
} SavePointActor;

typedef struct {
    s32 (*position_test)(SavePointActor *, vu0_q *);
} SavePointHooks;

extern SavePointActor *respawn_point_mobys[8];
extern SavePointActor *coll_hit_moby[];
extern SavePointHooks *class_vtable_get(s32, s32, s32);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, s32);
extern s32 collision_hit_material(void);
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);

/* Returns whether a point is safe to respawn at, moving it to the closest point a nearby
   save-point object offers. It fails on several surface types, more than 2 units off the ground,
   or on two object classes. */
s32 respawn_point_validate(vu0_q *position)
{
    s32 i;
    vu0_q ones = vu0_ones();
    vu0_q best_pos;
    f32 closest = 100000000.0f;
    f32 ground;
    for (i = 0; i < 8; ++i) {
        SavePointActor *actor = respawn_point_mobys[i];
        if (actor != NULL) {
            struct { vu0_q saved; vu0_q candidate; } work;
            SavePointHooks *hooks;
            s32 state;
            work.candidate = *position;
            hooks = class_vtable_get(actor->object_class,21,4);
            state = hooks->position_test(actor,&work.candidate);
            if (state == 2) {
                vu0_q delta = vu0_sub_xyz(*position, work.candidate);
                vu0_q lengths = vu0_reduce_xyz(vu0_square(delta), ones);
                f32 distance = vu0_read_x(lengths);
                work.saved = lengths;
                if (distance < closest) {
                    closest = distance;
                    best_pos = work.candidate;
                }
            } else if (state == 1) {
                return 0;
            }
        }
    }
    if (closest < 1048576.0f) {
        *position = best_pos;
    }
    ground = collision_ground_height(*position, 0.5f, 32.0f, 0, 0);
    switch (collision_hit_material()) {
        case 0: case 1: case 3: case 4: case 11: case 13:
            return 0;
    }
    {
        f32 displacement = ground - ((f32 *)position)[2];
        if ((displacement >= 0 ? displacement : -displacement) > 2.0f) {
            return 0;
        }
    }
    if (coll_sphere_push(position, 1.5f, 1, 0) && coll_hit_moby[0] != NULL) {
        s16 c = coll_hit_moby[0]->object_class;
        if (c == 0x24ba || c == 0x20be) {
            return 0;
        }
    }
    return 1;
}
