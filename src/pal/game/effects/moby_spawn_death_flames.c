/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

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

typedef u8 *TextureTable[0x80];

extern View cameras[];
extern s32 current_view;
extern s32 D_L00_00222390[2];
extern TextureTable particle_texture_lists;
f32 D_0021E8B8 = 2.0f;
s32 D_0021E8C0 = 0x204080;
s32 D_0021E8C4 = 0x62;

extern s32 moby_collect_volumes(void *, s32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern u8 *particle_spawn_falling_puff_pal(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_random_in_box(f32);
extern Reaction *moby_get_reaction_vars(void *);
extern s32 func_004757A0__pal(void *, s32, void *, s32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Moves a point. */
static __inline__ void move(vu0_q *point, vu0_q offset) {
    *point = vu0_add_xyz(*point, offset);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Throws sparks over an object that has a reaction set: two-layer ones on its collision spheres and
 * smoke on its capsules when it has any, else sparks on up to 16 points of its surface. */
void moby_spawn_death_flames(u8 *obj) {
    vu0_q points[16];
    f32 pair[2];
    Reaction *reaction = moby_get_reaction_vars(obj);

    if (reaction != 0) {
        s32 shapeCount = moby_collect_volumes(obj, 0);

        if (shapeCount != 0) {
            Shape *shape = (Shape *)0x70000000;
            s32 k;
            s32 n;

            for (k = 0; k < shapeCount; k++, shape++) {
                vu0_q start = shape->start;
                f32 radius = vec_w(start);

                if (radius == 0.0f) {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;
                    u8 *spark;

                    copy(&pos, start);
                    pos = with_w_one(pos);
                    vector_random_speed_pal(&offset, 0.0f, radius);
                    pos = vu0_add_xyz(pos, offset);
                    n = rand_range_signed_pal(2.0f, 5.0f);
                    size = rand_range_pal(0.7f, 1.0f) * radius;
                    particle_spawn_falling_puff_pal(&pos, D_L00_00222390, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x407FFF, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    spark = particle_spawn_falling_puff_pal(&pos, D_L00_00222390, (rand_int_pal(10, 15) * 5 + 2) / 6, 0x20FF, n, 0x30, 0x30,
                                             (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (spark != 0) {
                        spark[2] = *particle_texture_lists[0x198 / 4];
                    }
                } else {
                    vu0_q pos;
                    vu0_q jitter;
                    f32 size;
                    u8 *puff;
                    vu0_q from = with_w_one(start);
                    vu0_q to = with_w_one(shape->end);
                    f32 t = rand_range_pal(0.0f, 1.0f);

                    pos = vu0_lerp_xyz(from, to, vu0_float_x(t));
                    jitter = vector_random_in_box(radius * 0.4f);
                    move(&pos, jitter);
                    n = rand_range_signed_pal(2.0f, 5.0f);
                    size = rand_range_pal(0.7f, 1.0f) * radius;
                    puff = particle_spawn_falling_puff_pal(&pos, D_L00_00222390, (rand_int_pal(10, 15) * 5 + 2) / 6, 0, n, 0x4F, 0x4F,
                                             size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    if (puff != 0) {
                        puff[2] = *particle_texture_lists[D_0021E8C4];
                        puff[3] = 0x44;
                    }
                    puff = particle_spawn_falling_puff_pal(&pos, D_L00_00222390, (rand_int_pal(10, 15) * 5 + 2) / 6, D_0021E8C0, n, 0x20, 0x10,
                                             size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (puff != 0) {
                        puff[2] = *particle_texture_lists[0xD4 / 4];
                    }
                }
            }
        } else {
            s32 vf15;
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
            joints = reaction->f5E;
            pointCount = func_004757A0__pal(obj, 0x10, points, joints, D_0021E8B8);
            here = *(vu0_q *)(obj + 0x10);
            view = cameras[current_view].pos;
            angle = math_atan2_pal(vec_x(view) - vec_x(here), vec_y(view) - vec_y(here));
            for (j = 0; j < pointCount; j++) {
                n = rand_range_signed_pal(2.0f, 5.0f);
                size = rand_range_pal(0.6f, 1.0f) * 0.1f;
                speed = rand_range_pal(9.0f, 12.0f);
                vu0_sin_cos(angle_add_pal(angle, rand_range_signed_pal(0.0f, 1.3962634f)), pair, vf15);
                speed = rand_range_pal(0.0f, 12.0f);
                particle_spawn_falling_puff_pal(&points[j], D_L00_00222390, (rand_int_pal(30, 50) * 5 + 2) / 6, 0x407FFF, n, 0x7F, 0x7F,
                              size * 210000.0f, 0.01f * 210000.0f, 0.0012f, 1);
                n *= -2;
                spark = particle_spawn_falling_puff_pal(&points[j], D_L00_00222390, (rand_int_pal(30, 50) * 5 + 2) / 6, 0x20FF, n, 0x30, 0x30,
                                         (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.0012f, 0);
                if (spark != 0) {
                    spark[2] = *particle_texture_lists[0xD4 / 4];
                }
            }
        }
    }
}
