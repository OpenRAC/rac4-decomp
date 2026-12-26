/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 first;
    s32 second;
} ColorPair;

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0x5E];
    u16 f5E;
} Reaction;

typedef struct {
    vu0_q pos;
    u8 pad10[0x460];
} View;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} ParticleTextureLists;

extern View cameras[];
extern s32 current_view;
extern s32 D_002212B0[2];
extern ParticleTextureLists particle_texture_lists;
f32 D_0021E838 = 2.0f;

extern s32 moby_collect_volumes(void *, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_falling_puff(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_random_in_box(f32);
extern Reaction *moby_get_reaction_vars(void *);
extern s32 moby_random_points_in_volumes(void *, s32, void *, s32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Throws two-layer sparks in the two colors over an object: on its collision spheres and capsules
 * when it has any, else on up to 16 points of its surface. Kind 7 also picks the blend mode of the
 * outer spark at random. */
void moby_spawn_death_sparks(u8 *moby, ColorPair *colors, s32 mask, s32 kind) {
    s32 shapeCount = moby_collect_volumes(moby, 0);
    u8 *particle;

    if (shapeCount != 0) {
        Shape *shape = (Shape *)0x70000000;
        s32 k;
        s32 n;

        for (k = 0; k < shapeCount; k++, shape++) {
            vu0_q start = shape->start;
            vu0_q raw = shape->end;
            vu0_q end = raw;
            f32 radius = vec_w(start);

            if (vec_w(raw) == 0.0f) {
                vu0_q pos;
                vu0_q offset;
                f32 size;

                copy(&pos, start);
                pos = with_w_one(pos);
                vector_random_speed(&offset, 0.0f, radius);
                pos = vu0_add_xyz(pos, offset);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * radius;
                particle_spawn_falling_puff(&pos, D_002212B0, rand_int(10, 15), colors->first, n, 0x7F, 0x7F,
                              size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                particle = particle_spawn_falling_puff(&pos, D_002212B0, rand_int(10, 15), colors->second, n, 0x30, 0x30,
                                         size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = particle_texture_lists.fD4[0];
                    if (kind == 7) {
                        particle[3] = rand_below(5) ? 0x44 : 0x48;
                    }
                }
            } else {
                vu0_q pos;
                vu0_q jitter;
                f32 size;
                vu0_q from = with_w_one(start);
                vu0_q to = with_w_one(end);
                f32 t = rand_range(0.0f, 1.0f);

                pos = vu0_lerp_xyz(from, to, vu0_float_x(t));
                jitter = vector_random_in_box(radius * 0.4f);
                pos = vu0_add_xyz(pos, jitter);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * radius;
                particle_spawn_falling_puff(&pos, D_002212B0, rand_int(10, 15), colors->first, n, 0x7F, 0x7F,
                              size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                particle = particle_spawn_falling_puff(&pos, D_002212B0, rand_int(10, 15), colors->second, n, 0x30, 0x30,
                                         size * 6.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = particle_texture_lists.fD4[0];
                    if (kind == 7) {
                        particle[3] = rand_below(5) ? 0x44 : 0x48;
                    }
                }
            }
        }
    } else {
        vu0_q points[16];
        f32 pair[2];
        s32 vf15;
        Reaction *reaction;
        s32 pointCount;
        f32 angle;
        f32 speed;
        vu0_q view;
        vu0_q here;
        s32 joints;
        s32 i;
        s32 n;
        s32 j;
        f32 size;
        u8 *spark;

        for (i = 15; i != -1; i--) {
        }
        reaction = moby_get_reaction_vars(moby);
        joints = mask;
        if (reaction != 0 && joints == 0) {
            joints = reaction->f5E;
        }
        pointCount = moby_random_points_in_volumes(moby, 0x10, points, joints, D_0021E838);
        here = *(vu0_q *)(moby + 0x10);
        view = cameras[current_view].pos;
        angle = math_atan2(vec_x(view) - vec_x(here), vec_y(view) - vec_y(here));
        for (j = 0; j < pointCount; j++) {
            n = rand_range_signed(2.0f, 5.0f);
            size = rand_range(0.6f, 1.0f) * 0.1f;
            speed = rand_range(9.0f, 12.0f);
            vu0_sin_cos(angle_add(angle, rand_range_signed(0.0f, 1.3962634f)), pair, vf15);
            speed = rand_range(0.0f, 12.0f);
            particle_spawn_falling_puff(&points[j], D_002212B0, rand_int(30, 50), colors->first, n, 0x7F, 0x7F,
                          size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
            n *= -2;
            spark = particle_spawn_falling_puff(&points[j], D_002212B0, rand_int(30, 50), colors->second, n, 0x30, 0x30,
                                     (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
            if (spark != 0) {
                spark[2] = particle_texture_lists.fD4[0];
            }
        }
    }
}
