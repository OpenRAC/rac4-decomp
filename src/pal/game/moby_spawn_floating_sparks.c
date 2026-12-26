/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Sphere;

typedef struct {
    vu0_q sphere;
} Moby;

extern s32 D_0022121C[2];
extern u8 *particle_texture_lists[];

extern void moby_draw_sparkles(void *);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern s32 moby_get_random_surface_points(Moby *, vu0_q *, s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern u8 *particle_spawn_falling_flame(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* A 60 Hz frame count in 50 Hz frames, rounded. */
static __inline__ s32 to_pal_frames(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Fills an object with floating sparks; their number follows the volume of its bounding sphere and a density.
 * The empty loop is the one the disc has over the array of points. */
void moby_spawn_floating_sparks(void *unused, Moby *moby, s32 kind, s32 flags, f32 density) {
    Sphere sphere;
    vu0_q points[32];
    vu0_q position;
    vu0_q velocity;
    f32 radius;
    s32 count;
    s32 i, k;

    if (density > 0.5f) {
        callback_list_append_pal(D_0022121C, moby_draw_sparkles, moby);
    }
    sphere.q = moby->sphere;
    radius = sphere.f[3] * 0.0009765625f;
    count = radius * 4.18878f * radius * radius * 2.0f * density;
    if (count > 32) {
        count = 32;
    }
    if (count < 1) {
        count = 1;
    }
    for (k = 31; k != -1; k--) {
    }
    if (moby_get_random_surface_points(moby, points, count, flags)) {
        for (i = 0; i < count; i++) {
            s32 life = to_pal_frames(to_pal_frames(rand_int_pal(10, 40)));
            s32 spin;
            u8 *spark;

            position = points[i];
            velocity = 0;
            spin = rand_int_pal(-2, 4);
            spark = particle_spawn_falling_flame(&position, &velocity, life, 0x402010, spin, 32, 0, 0, 21000.0f, 42000.0f, rand_range_pal(-2.0f, -4.0f) * 0.00040000002f);
            if (spark != 0) {
                s32 pick = rand_int_pal(0, 3);

                if (pick == 0) {
                    spark[2] = particle_texture_lists[102][0];
                } else if (pick == 1) {
                    spark[2] = particle_texture_lists[23][0];
                } else if (pick >= 2) {
                    spark[2] = particle_texture_lists[97][10];
                }
            }
        }
    }
}
