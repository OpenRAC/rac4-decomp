/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
} Moby;
typedef struct {
    u8 pad0[0xA8];
    f32 fA8;
} Hero;
typedef struct {
    u8 pad0[3];
    u8 blend_mode;
} Particle;

extern Hero *hero_pointers_pal[];
extern f32 rand_range_pal(f32, f32);
extern Particle *particle_spawn_over_floor(vu0_q *, vu0_q *, s32, f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);

/* Throws one spark from the object, straight away from the ground below it. drift is read before it is set, as on the disc: x, y, z and w are set one by one. */
void splash_spawn_spark(Moby *moby) {
    vu0_q place, drift;
    f32 part;
    Particle *spark;

    up_vector_at(&moby->pos, &place, 0);
    place = vu0_resize_copy(place, -1.0f);
    place = vu0_add_xyz(moby->pos, place);
    part = rand_range_pal(-1.0f, 1.0f);
    drift = vu0_set_x(drift, vu0_float_x(part));
    part = rand_range_pal(-1.0f, 1.0f);
    drift = vu0_set_y(drift, vu0_float_x(part));
    part = rand_range_pal(0.5f, 1.0f);
    drift = vu0_set_z(drift, vu0_float_x(part));
    drift = vu0_set_w(drift, vu0_w_bits(0));
    part = rand_range_pal(0.0040000002f, 0.012000001f);
    drift = vu0_resize_copy(drift, part);
    spark = particle_spawn_over_floor(&place, &drift, 0x8805A182, rand_range_pal(0.05f, 0.15f) * 210000.0f, vu0_load_f(&(*hero_pointers_pal)->fA8) + 1.0f);
    if (spark) {
        spark->blend_mode = 0x44;
    }
}
