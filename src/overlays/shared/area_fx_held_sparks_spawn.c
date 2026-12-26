/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Holder;

typedef struct {
    u8 pad0[0x18];
    Holder *holder;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Object;

typedef struct {
    vu0_q q;
} Vector;

extern s32 D_002239D0[2];
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_int(s32, s32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);

/* Throws five pairs of sparks at random points round the object that is held. */
void area_fx_held_sparks_spawn(Object *object)
{
    vu0_q position;
    Vector origin;
    vu0_q zero = vu0_zero_q();
    s32 inner = 0x20207F;
    s32 outer = 0x4040FF;
    s32 i;

    origin.q = object->vars->holder->position;
    for (i = 0; i < 5; i++) {
        f32 radius = rand_range(0.01f, 0.8f);
        f32 yaw = rand_angle();
        vu0_q offset;
        s32 alpha;
        u8 *spark;

        offset = vector_from_angles(D_002239D0, radius, yaw, rand_range(0.0f, 3.1415927f));
        position = offset;
        position = vu0_add_xyz(position, origin.q);
        alpha = rand_int(0, 111);
        spark = particle_spawn_flat_ring(&position, rand_int(12, 20), 0.13375f, 0.2675f, inner | (alpha << 24), 0, 1, zero, 0.0f, 0);
        if (spark != 0) {
            spark[9] = 0x74;
        }
        spark = particle_spawn_flat_ring(&position, rand_int(12, 20), 0.0875f, 0.175f, outer | (alpha << 24), 1, 1, zero, 0.0f, 0);
        if (spark != 0) {
            spark[9] = 0x74;
        }
    }
}
