/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { vu0_q a, b; } Shape;
typedef struct { u8 pad[0x5E]; u16 f5E; } Rec;
typedef struct { vu0_q pos; u8 pad10[0x460]; } Cam;
extern u8 D_002212B0[8];
extern u8 particle_texture_lists[];
extern Cam cameras[];
extern s32 current_view;
f32 D_0021E838 = 2.0f;
s32 death_flame_texture_index = 0x62;
s32 death_flame_smoke_color = 0x204080;
extern Rec *moby_get_reaction_vars(void *);
extern s32 moby_collect_volumes(void *, void *);
extern vu0_q vector_random_in_box(f32);
extern f32 vector_random_speed(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_spawn_falling_puff(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 moby_random_points_in_volumes(void *, s32, void *, s32, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Spawns flames on a dying moby, on its collision shapes or surface points. */
void moby_spawn_death_flames(u8 *moby) {
    vu0_q points[16];
    f32 pair[2];
    s32 vf15;
    vu0_q a[1];
    vu0_q off[1];
    Rec *r;
    s32 shape_count;
    s32 point_count;
    s32 n;
    s32 k;
    s32 j;
    u8 *textures;
    f32 angle;
    s32 i;
    u8 *table;
    vu0_q view, here;

    r = moby_get_reaction_vars(moby);
    if (r == 0) {
        return;
    }
    shape_count = moby_collect_volumes(moby, 0);
    if (shape_count != 0) {
        Shape *shape = (Shape *)0x70000000;

        for (k = 0; k < shape_count; k++, shape++) {
            f32 size;
            f32 w;
            vu0_q q;

            q = shape->a;
            w = vec_w(q);
            textures = particle_texture_lists;
            if (w == 0.0f) {
                u8 *particle;

                copy(&a[0], q);
                a[0] = vu0_set_w_one(a[0]);
                vector_random_speed(off, 0.0f, w);
                a[0] = vu0_add_xyz(a[0], off[0]);
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * w;
                particle_spawn_falling_puff(a, D_002212B0, rand_int(10, 15), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                particle = particle_spawn_falling_puff(a, D_002212B0, rand_int(10, 15), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + 0x198);
                }
            } else {
                u8 *particle;
                vu0_q c;
                vu0_q from = vu0_set_w_one(q);
                vu0_q to = shape->b;
                f32 t = rand_range(0.0f, 1.0f);

                c = vu0_lerp_xyz(from, vu0_set_w_one(to), vu0_float_x(t));
                add_to(&c, vector_random_in_box(w * 0.4f));
                n = rand_range_signed(2.0f, 5.0f);
                size = rand_range(0.7f, 1.0f) * w;
                particle = particle_spawn_falling_puff(&c, D_002212B0, rand_int(10, 15), 0, n, 0x4F, 0x4F, size * 210000.0f, 0.01f * 210000.0f, -0.00083333335f, 1);
                n *= -2;
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + death_flame_texture_index * 4);
                    particle[3] = 0x44;
                }
                particle = particle_spawn_falling_puff(&c, D_002212B0, rand_int(10, 15), death_flame_smoke_color, n, 0x20, 0x10, size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 0);
                if (particle != 0) {
                    particle[2] = **(u8 **)(textures + 0xD4);
                }
            }
        }
        return;
    }
    for (i = 15; i != -1; i--) {
    }
    point_count = moby_random_points_in_volumes(moby, 0x10, points, r->f5E, D_0021E838);
    here = *(vu0_q *)(moby + 0x10);
    view = cameras[current_view].pos;
    angle = math_atan2(vec_x(view) - vec_x(here), vec_y(view) - vec_y(here));
    for (j = 0; j < point_count; j++) {
        f32 size;
        u8 *particle;

        n = rand_range_signed(2.0f, 5.0f);
        size = rand_range(0.6f, 1.0f) * 0.1f;
        rand_range(9.0f, 12.0f);
        vu0_sin_cos(angle_add(angle, rand_range_signed(0.0f, 1.3962634f)), pair, vf15);
        rand_range(0.0f, 12.0f);
        particle_spawn_falling_puff(&points[j], D_002212B0, rand_int(30, 50), 0x407FFF, n, 0x7F, 0x7F, size * 210000.0f, 0.01f * 210000.0f, 0.00083333335f, 1);
        table = particle_texture_lists;
        n *= -2;
        particle = particle_spawn_falling_puff(&points[j], D_002212B0, rand_int(30, 50), 0x20FF, n, 0x30, 0x30, (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.00083333335f, 0);
        if (particle != 0) {
            particle[2] = **(u8 **)(table + 0xD4);
        }
    }
}
